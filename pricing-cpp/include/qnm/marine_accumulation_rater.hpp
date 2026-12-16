// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine accumulation inputs as supplied by the quoting front ends.
struct MarineAccumulationInput {
    std::string accumulation_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string country_code{};
    double deductible_amount{};
    std::string contact_email{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string insured_name{};
    double tax_amount{};
    std::string created_by{};
    std::string peril_code{};
};

/// MarineAccumulationRater reports on marine accumulation for the nightly close.
class MarineAccumulationRater {
public:
    explicit MarineAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineAccumulationInput& in) const;
    double rateSurchargeByClass(const MarineAccumulationInput& in) const;
    double rateDiscountForPeril(const MarineAccumulationInput& in) const;
    double rateBrokerage(const MarineAccumulationInput& in) const;
    double rateLevyByAge(const MarineAccumulationInput& in) const;
    double rateReserveByRoute(const MarineAccumulationInput& in) const;
    double rateLevyByRoute(const MarineAccumulationInput& in) const;
    double rateSurchargeForPeril(const MarineAccumulationInput& in) const;
    double rateDiscountForTerm(const MarineAccumulationInput& in) const;
    double rateDiscountByRoute(const MarineAccumulationInput& in) const;
    double rateCommissionByRoute(const MarineAccumulationInput& in) const;
    std::vector<std::string> validate(const MarineAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
