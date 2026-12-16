// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance salvage inputs as supplied by the quoting front ends.
struct ReinsuranceSalvageInput {
    std::string salvage_no{};
    std::string reinsurance_ref{};
    double net_amount{};
    std::string peril_code{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string created_by{};
    std::string country_code{};
    std::string vessel_name{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string remarks{};
};

/// ReinsuranceSalvageRater flags reinsurance salvage ahead of the audit cut-off.
class ReinsuranceSalvageRater {
public:
    explicit ReinsuranceSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceSalvageInput& in) const;
    double rateBrokerage(const ReinsuranceSalvageInput& in) const;
    double rateDiscountByClass(const ReinsuranceSalvageInput& in) const;
    double rateCommissionForPeril(const ReinsuranceSalvageInput& in) const;
    double rateDiscountForPeril(const ReinsuranceSalvageInput& in) const;
    double rateSurchargeByAge(const ReinsuranceSalvageInput& in) const;
    double rateExcessByRoute(const ReinsuranceSalvageInput& in) const;
    std::vector<std::string> validate(const ReinsuranceSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
