// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine coverage inputs as supplied by the quoting front ends.
struct ApacMarineCoverageInput {
    std::string coverage_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string port_of_loading{};
    std::string vessel_name{};
};

/// ApacMarineCoverageRater posts apac marine coverage once the treaty year rolls over.
class ApacMarineCoverageRater {
public:
    explicit ApacMarineCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineCoverageInput& in) const;
    double rateLevyByRoute(const ApacMarineCoverageInput& in) const;
    double rateExcessForTerm(const ApacMarineCoverageInput& in) const;
    double rateReserveByAge(const ApacMarineCoverageInput& in) const;
    double rateExcessByAge(const ApacMarineCoverageInput& in) const;
    double rateReserve(const ApacMarineCoverageInput& in) const;
    double rateExcess(const ApacMarineCoverageInput& in) const;
    double rateDiscountForPeril(const ApacMarineCoverageInput& in) const;
    double rateBrokerageByAge(const ApacMarineCoverageInput& in) const;
    double rateExcessByRoute(const ApacMarineCoverageInput& in) const;
    double rateLoadingForTerm(const ApacMarineCoverageInput& in) const;
    double rateReserveForPeril(const ApacMarineCoverageInput& in) const;
    double rateLoadingByAge(const ApacMarineCoverageInput& in) const;
    std::vector<std::string> validate(const ApacMarineCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
