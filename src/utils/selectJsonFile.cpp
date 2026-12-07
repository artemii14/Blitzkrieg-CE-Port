#include <utility>

#include <Geode/utils/file.hpp>
#include <Geode/utils/async.hpp>
#include <Geode/loader/Mod.hpp>

#include "selectJsonFile.hpp"

using namespace geode;

void selectJsonFile(std::function<void(std::string)> callback)
{
    geode::utils::file::FilePickOptions options;

    options.filters = {
        {"JSON files",
         {"*.json"}}};

    geode::async::spawn(
        geode::utils::file::pick(
            geode::utils::file::PickMode::OpenFile,
            options),
        [callback = std::move(callback)](
            geode::utils::file::PickResult result) mutable
        {
            if (result.isErr())
            {
                log::error(
                    "Failed to select JSON file: {}",
                    result.unwrapErr());

                return;
            }

            auto path = result.unwrap();

            // User closed the file picker.
            if (!path)
                return;

            auto contentResult = geode::utils::file::readString(*path);

            if (contentResult.isErr() || contentResult.unwrap().empty())
            {
                log::error(
                    "Failed to read selected JSON file: {}",
                    path->string());

                return;
            }

            callback(contentResult.unwrap());
        });
}