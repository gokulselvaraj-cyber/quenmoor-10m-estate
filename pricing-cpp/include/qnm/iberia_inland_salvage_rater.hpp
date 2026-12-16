// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland salvage inputs as supplied by the quoting front ends.
struct IberiaInlandSalvageInput {
    std::string salvage_no{};
    std::string inland_ref{};
    std::string created_ts{};
    int container_count{};
    std::string expiry_date{};
    std::string status_code{};
    std::string currency_code{};
    std::string effective_date{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string updated_ts{};
    std::string cargo_class{};
    std::string settlement_date{};
};

/// IberiaInlandSalvageRater enriches iberia inland salvage once the treaty year rolls over.
class IberiaInlandSalvageRater {
public:
    explicit IberiaInlandSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandSalvageInput& in) const;
    double rateDiscountForTerm(const IberiaInlandSalvageInput& in) const;
    double rateLevyByAge(const IberiaInlandSalvageInput& in) const;
    double rateDiscountByAge(const IberiaInlandSalvageInput& in) const;
    double rateLoadingForPeril(const IberiaInlandSalvageInput& in) const;
    double rateBrokerageByClass(const IberiaInlandSalvageInput& in) const;
    double rateDiscountByClass(const IberiaInlandSalvageInput& in) const;
    std::vector<std::string> validate(const IberiaInlandSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
