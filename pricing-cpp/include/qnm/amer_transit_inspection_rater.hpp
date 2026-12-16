// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit inspection inputs as supplied by the quoting front ends.
struct AmerTransitInspectionInput {
    std::string inspection_no{};
    std::string transit_ref{};
    int container_count{};
    std::string country_code{};
    std::string effective_date{};
    std::string currency_code{};
    double deductible_amount{};
    bool approved_flag{};
    int priority{};
    std::string port_of_discharge{};
};

/// AmerTransitInspectionRater validates amer transit inspection once the treaty year rolls over.
class AmerTransitInspectionRater {
public:
    explicit AmerTransitInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitInspectionInput& in) const;
    double rateExcess(const AmerTransitInspectionInput& in) const;
    double rateLoadingByAge(const AmerTransitInspectionInput& in) const;
    double rateDiscountForTerm(const AmerTransitInspectionInput& in) const;
    double rateLoadingByClass(const AmerTransitInspectionInput& in) const;
    double rateDiscount(const AmerTransitInspectionInput& in) const;
    std::vector<std::string> validate(const AmerTransitInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
