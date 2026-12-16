// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker salvage inputs as supplied by the quoting front ends.
struct EmeaBrokerSalvageInput {
    std::string salvage_no{};
    std::string broker_ref{};
    std::string voyage_ref{};
    double gross_amount{};
    bool cancelled_flag{};
    int line_count{};
    std::string currency_code{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string cargo_class{};
    double deductible_amount{};
};

/// EmeaBrokerSalvageRater reverses emea broker salvage so finance can reconcile.
class EmeaBrokerSalvageRater {
public:
    explicit EmeaBrokerSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerSalvageInput& in) const;
    double rateLoadingForTerm(const EmeaBrokerSalvageInput& in) const;
    double rateDiscount(const EmeaBrokerSalvageInput& in) const;
    double rateLevy(const EmeaBrokerSalvageInput& in) const;
    double rateLevyByAge(const EmeaBrokerSalvageInput& in) const;
    double rateCommissionByRoute(const EmeaBrokerSalvageInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
