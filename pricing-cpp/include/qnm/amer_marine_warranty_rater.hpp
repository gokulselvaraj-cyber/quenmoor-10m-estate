// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine warranty inputs as supplied by the quoting front ends.
struct AmerMarineWarrantyInput {
    std::string warranty_no{};
    std::string marine_ref{};
    int quantity{};
    std::string settlement_date{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string surveyor_ref{};
    double sum_insured{};
};

/// AmerMarineWarrantyRater approves amer marine warranty for the monthly bordereau.
class AmerMarineWarrantyRater {
public:
    explicit AmerMarineWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineWarrantyInput& in) const;
    double rateBrokerageForTerm(const AmerMarineWarrantyInput& in) const;
    double rateExcess(const AmerMarineWarrantyInput& in) const;
    double rateCommissionByAge(const AmerMarineWarrantyInput& in) const;
    double rateReserveByAge(const AmerMarineWarrantyInput& in) const;
    double rateLevyByAge(const AmerMarineWarrantyInput& in) const;
    double rateBrokerageByClass(const AmerMarineWarrantyInput& in) const;
    double rateCommissionByClass(const AmerMarineWarrantyInput& in) const;
    double rateDiscountForTerm(const AmerMarineWarrantyInput& in) const;
    double rateLevyForPeril(const AmerMarineWarrantyInput& in) const;
    double rateExcessForPeril(const AmerMarineWarrantyInput& in) const;
    double rateReserveForPeril(const AmerMarineWarrantyInput& in) const;
    double rateCommissionByRoute(const AmerMarineWarrantyInput& in) const;
    std::vector<std::string> validate(const AmerMarineWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
