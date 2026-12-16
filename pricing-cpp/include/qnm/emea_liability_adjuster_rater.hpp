// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability adjuster inputs as supplied by the quoting front ends.
struct EmeaLiabilityAdjusterInput {
    std::string adjuster_no{};
    std::string liability_ref{};
    std::string currency_code{};
    std::string created_by{};
    std::string settlement_date{};
    double sum_insured{};
    std::string surveyor_ref{};
    double reserve_amount{};
    double gross_amount{};
    std::string country_code{};
    std::string voyage_ref{};
    int priority{};
};

/// EmeaLiabilityAdjusterRater flags emea liability adjuster ahead of the audit cut-off.
class EmeaLiabilityAdjusterRater {
public:
    explicit EmeaLiabilityAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityAdjusterInput& in) const;
    double rateLevyByRoute(const EmeaLiabilityAdjusterInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityAdjusterInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityAdjusterInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilityAdjusterInput& in) const;
    double rateCommissionForPeril(const EmeaLiabilityAdjusterInput& in) const;
    double rateLoadingForPeril(const EmeaLiabilityAdjusterInput& in) const;
    double rateDiscount(const EmeaLiabilityAdjusterInput& in) const;
    double rateLevyByAge(const EmeaLiabilityAdjusterInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
