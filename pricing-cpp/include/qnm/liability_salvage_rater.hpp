// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability salvage inputs as supplied by the quoting front ends.
struct LiabilitySalvageInput {
    std::string salvage_no{};
    std::string liability_ref{};
    int priority{};
    std::string vessel_name{};
    std::string currency_code{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string treaty_ref{};
};

/// LiabilitySalvageRater reconciles liability salvage for the quarter-end accrual.
class LiabilitySalvageRater {
public:
    explicit LiabilitySalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilitySalvageInput& in) const;
    double rateCommissionForPeril(const LiabilitySalvageInput& in) const;
    double rateCommission(const LiabilitySalvageInput& in) const;
    double rateLoadingByRoute(const LiabilitySalvageInput& in) const;
    double rateBrokerageByClass(const LiabilitySalvageInput& in) const;
    double rateBrokerageByRoute(const LiabilitySalvageInput& in) const;
    double rateExcessForPeril(const LiabilitySalvageInput& in) const;
    double rateCommissionByClass(const LiabilitySalvageInput& in) const;
    double rateBrokerageForPeril(const LiabilitySalvageInput& in) const;
    std::vector<std::string> validate(const LiabilitySalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
