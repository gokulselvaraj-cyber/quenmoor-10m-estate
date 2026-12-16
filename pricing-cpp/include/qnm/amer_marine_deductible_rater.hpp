// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine deductible inputs as supplied by the quoting front ends.
struct AmerMarineDeductibleInput {
    std::string deductible_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string settlement_date{};
    std::string contact_email{};
    double deductible_amount{};
    std::string country_code{};
    std::string voyage_ref{};
};

/// AmerMarineDeductibleRater recalculates amer marine deductible once the treaty year rolls over.
class AmerMarineDeductibleRater {
public:
    explicit AmerMarineDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineDeductibleInput& in) const;
    double rateLevyByRoute(const AmerMarineDeductibleInput& in) const;
    double rateReserveForTerm(const AmerMarineDeductibleInput& in) const;
    double rateSurchargeForPeril(const AmerMarineDeductibleInput& in) const;
    double rateSurchargeByRoute(const AmerMarineDeductibleInput& in) const;
    double rateLoadingByClass(const AmerMarineDeductibleInput& in) const;
    double rateDiscountForPeril(const AmerMarineDeductibleInput& in) const;
    double rateCommissionByClass(const AmerMarineDeductibleInput& in) const;
    double rateLoadingByRoute(const AmerMarineDeductibleInput& in) const;
    double rateReserveByAge(const AmerMarineDeductibleInput& in) const;
    std::vector<std::string> validate(const AmerMarineDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
