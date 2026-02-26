#include <algorithm>
#include <charconv>
#include <functional>
#include <optional>
#include <string>
#include <stdexcept>
#include <system_error>
#include <vector>
#include <format>
#include <map>
#include <any>
#include <print>

// 参数信息
struct arginfo {
    std::optional<std::string> short_setting;
    std::string long_setting;
    std::function<std::any(const std::string_view)> converter;
};

// 参数解析器
class argparser {
public:
    template <typename T>
    void add_argument(std::optional<std::string> short_setting, std::string long_setting) {
        // 长短选项的前缀
        constexpr auto short_setting_prefix = "-";
        constexpr auto long_setting_prefix = "--";

        // 如果选项前缀不合法，则抛出异常
        if (short_setting.has_value() && !short_setting.value().starts_with(short_setting_prefix))
            throw std::invalid_argument{std::format("argparser: short setting {} is illegal.", short_setting.value())};

        if (!long_setting.starts_with(long_setting_prefix))
            throw std::invalid_argument{std::format("argparser: long setting {} is illegal.", long_setting)};

        // 用于在 parse 阶段将 cstring 转换为指定类型
        auto converter = [] (const std::string_view argument) -> std::any {
            // 存储解析结果的变量
            T value;

            // 解析字符串并检查是否成功
            auto [illegal_pos_ptr, error_code] = std::from_chars<T>(argument.begin(), argument.end(), value);
            if (error_code != std::errc{})
                throw std::invalid_argument{std::format("argparser: argument {} cannot be parsed.", argument)};

            std::println("{}", value);

            return value;
        };

        // 记录要提取的参数
        infos.emplace_back(short_setting, long_setting, converter);
    }

    // 仅提供长选项时
    template <typename T>
    void add_argument(std::string long_arg) {
        add_argument<T>(std::nullopt, long_arg);
    }

    void parse(int argc, char* argv[]) {
        // 若不包含任何选项，则直接返回
        if (argc == 1)
            return;

        for (int index = 1; index < argc; ) {
            // 获取当前的选项
            std::string curr_setting = argv[index++];
            auto result = std::ranges::find_if(infos, [&curr_setting] (const arginfo& info) {
                return info.short_setting == curr_setting || info.long_setting == curr_setting;
            });

            // 不存在该选项则跳过
            if (result == infos.end())
                throw std::runtime_error{std::format("argparse: Unsupported argument: {}.", curr_setting)};

            // 如果超出边界
            // 则证明未提供
            if (index >= argc)
                throw std::runtime_error{std::format("argparser: setting {} has no argument provided.", curr_setting)};

            // 记录值
            constexpr auto long_setting_name_begin = 2;
            auto& curr_arg_info = *result;
            arguments[curr_arg_info.long_setting.substr(long_setting_name_begin)] = curr_arg_info.converter(argv[index++]);
        }
    }

    // 获取指定选项的参数
    template <typename T>
    T get(std::string setting) {
        // 如果不存在这个选项，则抛出异常
        if (!arguments.contains(setting))
            throw std::runtime_error{"argparser: trying to access non-exist arg."};

        if (!arguments.at(setting).has_value())
            throw std::runtime_error{"argparser: argument has no value."};

        // 取得值并转换为预期类型返回
        auto& value = arguments.at(setting);
        return std::any_cast<T>(value);
    }
private:
    std::vector<arginfo> infos;
    std::map<std::string, std::any> arguments;
};
