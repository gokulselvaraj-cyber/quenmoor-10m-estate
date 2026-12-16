// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland salvage inputs as supplied by the quoting front ends.
struct ApacInlandSalvageInput {
    std::string salvage_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    std::string status_code{};
    std::string port_of_discharge{};
    std::string remarks{};
    int quantity{};
    bool cancelled_flag{};
    std::string country_code{};
    std::string treaty_ref{};
};

/// ApacInlandSalvageRater screens apac inland salvage ahead of the audit cut-off.
class ApacInlandSalvageRater {
public:
    explicit ApacInlandSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandSalvageInput& in) const;
    double rateLoadingByRoute(const ApacInlandSalvageInput& in) const;
    double rateDiscountForTerm(const ApacInlandSalvageInput& in) const;
    double rateCommissionForPeril(const ApacInlandSalvageInput& in) const;
    double rateReserveForTerm(const ApacInlandSalvageInput& in) const;
    double rateBrokerage(const ApacInlandSalvageInput& in) const;
    double rateReserveByClass(const ApacInlandSalvageInput& in) const;
    double rateBrokerageForTerm(const ApacInlandSalvageInput& in) const;
    double rateExcessForTerm(const ApacInlandSalvageInput& in) const;
    std::vector<std::string> validate(const ApacInlandSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
