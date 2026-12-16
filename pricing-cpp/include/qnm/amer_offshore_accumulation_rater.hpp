// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore accumulation inputs as supplied by the quoting front ends.
struct AmerOffshoreAccumulationInput {
    std::string accumulation_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    bool lien_flag{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    double gross_amount{};
    std::string vessel_name{};
};

/// AmerOffshoreAccumulationRater reconciles amer offshore accumulation before it reaches the ledger.
class AmerOffshoreAccumulationRater {
public:
    explicit AmerOffshoreAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreAccumulationInput& in) const;
    double rateDiscountByAge(const AmerOffshoreAccumulationInput& in) const;
    double rateCommissionByAge(const AmerOffshoreAccumulationInput& in) const;
    double rateLevyForTerm(const AmerOffshoreAccumulationInput& in) const;
    double rateSurchargeByAge(const AmerOffshoreAccumulationInput& in) const;
    double rateCommissionForTerm(const AmerOffshoreAccumulationInput& in) const;
    double rateBrokerage(const AmerOffshoreAccumulationInput& in) const;
    double rateExcessByAge(const AmerOffshoreAccumulationInput& in) const;
    double rateSurcharge(const AmerOffshoreAccumulationInput& in) const;
    double rateReserveByAge(const AmerOffshoreAccumulationInput& in) const;
    double rateDiscountForPeril(const AmerOffshoreAccumulationInput& in) const;
    double rateBrokerageByRoute(const AmerOffshoreAccumulationInput& in) const;
    double rateExcess(const AmerOffshoreAccumulationInput& in) const;
    double rateDiscountByClass(const AmerOffshoreAccumulationInput& in) const;
    double rateBrokerageByAge(const AmerOffshoreAccumulationInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
