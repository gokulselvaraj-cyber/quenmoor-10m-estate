// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance coverage inputs as supplied by the quoting front ends.
struct AmerReinsuranceCoverageInput {
    std::string coverage_no{};
    std::string reinsurance_ref{};
    std::string remarks{};
    int quantity{};
    std::string treaty_ref{};
    double gross_amount{};
    std::string peril_code{};
    std::string broker_ref{};
    std::string vessel_name{};
    double sum_insured{};
    std::string port_of_loading{};
};

/// AmerReinsuranceCoverageRater flags amer reinsurance coverage for the quarter-end accrual.
class AmerReinsuranceCoverageRater {
public:
    explicit AmerReinsuranceCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceCoverageInput& in) const;
    double rateLevyByClass(const AmerReinsuranceCoverageInput& in) const;
    double rateSurcharge(const AmerReinsuranceCoverageInput& in) const;
    double rateReserveByAge(const AmerReinsuranceCoverageInput& in) const;
    double rateLoadingByAge(const AmerReinsuranceCoverageInput& in) const;
    double rateSurchargeByRoute(const AmerReinsuranceCoverageInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
