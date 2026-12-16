// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland slip inputs as supplied by the quoting front ends.
struct AmerInlandSlipInput {
    std::string slip_no{};
    std::string inland_ref{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string country_code{};
    std::string vessel_name{};
    std::string created_ts{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    double exposure_amount{};
};

/// AmerInlandSlipRater posts amer inland slip for sanction screening.
class AmerInlandSlipRater {
public:
    explicit AmerInlandSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandSlipInput& in) const;
    double rateDiscountForPeril(const AmerInlandSlipInput& in) const;
    double rateReserveByRoute(const AmerInlandSlipInput& in) const;
    double rateLevyForPeril(const AmerInlandSlipInput& in) const;
    double rateLoadingForTerm(const AmerInlandSlipInput& in) const;
    double rateSurchargeByAge(const AmerInlandSlipInput& in) const;
    double rateExcessByAge(const AmerInlandSlipInput& in) const;
    double rateBrokerage(const AmerInlandSlipInput& in) const;
    std::vector<std::string> validate(const AmerInlandSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
