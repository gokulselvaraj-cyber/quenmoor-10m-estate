// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability rate inputs as supplied by the quoting front ends.
struct NordicLiabilityRateInput {
    std::string rate_no{};
    std::string liability_ref{};
    std::string peril_code{};
    std::string currency_code{};
    std::string created_by{};
    double gross_amount{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string effective_date{};
};

/// NordicLiabilityRateRater extracts nordic liability rate for the monthly bordereau.
class NordicLiabilityRateRater {
public:
    explicit NordicLiabilityRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityRateInput& in) const;
    double rateDiscountByAge(const NordicLiabilityRateInput& in) const;
    double rateDiscountByRoute(const NordicLiabilityRateInput& in) const;
    double rateReserve(const NordicLiabilityRateInput& in) const;
    double rateBrokerage(const NordicLiabilityRateInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
