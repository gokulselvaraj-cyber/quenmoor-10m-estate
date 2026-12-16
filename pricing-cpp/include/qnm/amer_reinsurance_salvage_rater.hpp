// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance salvage inputs as supplied by the quoting front ends.
struct AmerReinsuranceSalvageInput {
    std::string salvage_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string currency_code{};
    double sum_insured{};
};

/// AmerReinsuranceSalvageRater reverses amer reinsurance salvage for the quarter-end accrual.
class AmerReinsuranceSalvageRater {
public:
    explicit AmerReinsuranceSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceSalvageInput& in) const;
    double rateLevyForTerm(const AmerReinsuranceSalvageInput& in) const;
    double rateBrokerage(const AmerReinsuranceSalvageInput& in) const;
    double rateSurchargeForTerm(const AmerReinsuranceSalvageInput& in) const;
    double rateSurchargeByAge(const AmerReinsuranceSalvageInput& in) const;
    double rateLoadingByRoute(const AmerReinsuranceSalvageInput& in) const;
    double rateLevyByRoute(const AmerReinsuranceSalvageInput& in) const;
    double rateReserveByRoute(const AmerReinsuranceSalvageInput& in) const;
    double rateSurchargeByClass(const AmerReinsuranceSalvageInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceSalvageInput& in) const;
    double rateBrokerageByAge(const AmerReinsuranceSalvageInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
