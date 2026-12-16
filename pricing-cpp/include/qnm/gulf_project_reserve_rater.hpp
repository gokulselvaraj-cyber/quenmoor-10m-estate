// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project reserve inputs as supplied by the quoting front ends.
struct GulfProjectReserveInput {
    std::string reserve_no{};
    std::string project_ref{};
    std::string cargo_class{};
    std::string status_code{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string insured_name{};
    bool approved_flag{};
    std::string vessel_name{};
    double exposure_amount{};
};

/// GulfProjectReserveRater validates gulf project reserve for the nightly close.
class GulfProjectReserveRater {
public:
    explicit GulfProjectReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectReserveInput& in) const;
    double rateLevyByRoute(const GulfProjectReserveInput& in) const;
    double rateSurchargeByRoute(const GulfProjectReserveInput& in) const;
    double rateDiscountForTerm(const GulfProjectReserveInput& in) const;
    double rateExcessByAge(const GulfProjectReserveInput& in) const;
    double rateDiscountByRoute(const GulfProjectReserveInput& in) const;
    std::vector<std::string> validate(const GulfProjectReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
