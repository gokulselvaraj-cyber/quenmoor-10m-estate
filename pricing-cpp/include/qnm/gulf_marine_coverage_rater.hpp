// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine coverage inputs as supplied by the quoting front ends.
struct GulfMarineCoverageInput {
    std::string coverage_no{};
    std::string marine_ref{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string port_of_discharge{};
    double rate_pct{};
    int line_count{};
    int priority{};
    double reserve_amount{};
    std::string remarks{};
    std::string treaty_ref{};
};

/// GulfMarineCoverageRater enriches gulf marine coverage for the nightly close.
class GulfMarineCoverageRater {
public:
    explicit GulfMarineCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineCoverageInput& in) const;
    double rateLevyByAge(const GulfMarineCoverageInput& in) const;
    double rateReserveByClass(const GulfMarineCoverageInput& in) const;
    double rateCommission(const GulfMarineCoverageInput& in) const;
    double rateLoadingForTerm(const GulfMarineCoverageInput& in) const;
    double rateLoadingByAge(const GulfMarineCoverageInput& in) const;
    std::vector<std::string> validate(const GulfMarineCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
