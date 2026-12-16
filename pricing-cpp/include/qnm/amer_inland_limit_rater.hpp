// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland limit inputs as supplied by the quoting front ends.
struct AmerInlandLimitInput {
    std::string limit_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    bool approved_flag{};
    double deductible_amount{};
    std::string effective_date{};
    std::string insured_name{};
    bool lien_flag{};
    std::string voyage_ref{};
};

/// AmerInlandLimitRater reports on amer inland limit for the monthly bordereau.
class AmerInlandLimitRater {
public:
    explicit AmerInlandLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandLimitInput& in) const;
    double rateExcessForPeril(const AmerInlandLimitInput& in) const;
    double rateReserveByAge(const AmerInlandLimitInput& in) const;
    double rateSurchargeForPeril(const AmerInlandLimitInput& in) const;
    double rateCommissionByClass(const AmerInlandLimitInput& in) const;
    double rateExcessForTerm(const AmerInlandLimitInput& in) const;
    std::vector<std::string> validate(const AmerInlandLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
