// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine port inputs as supplied by the quoting front ends.
struct AmerMarinePortInput {
    std::string port_no{};
    std::string marine_ref{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string created_ts{};
    double rate_pct{};
    int container_count{};
    std::string insured_name{};
    std::string treaty_ref{};
    std::string effective_date{};
    std::string created_by{};
    std::string broker_ref{};
};

/// AmerMarinePortRater posts amer marine port for sanction screening.
class AmerMarinePortRater {
public:
    explicit AmerMarinePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarinePortInput& in) const;
    double rateSurchargeByAge(const AmerMarinePortInput& in) const;
    double rateLevyForTerm(const AmerMarinePortInput& in) const;
    double rateReserve(const AmerMarinePortInput& in) const;
    double rateDiscountForPeril(const AmerMarinePortInput& in) const;
    double rateCommissionByClass(const AmerMarinePortInput& in) const;
    double rateExcessForPeril(const AmerMarinePortInput& in) const;
    double rateExcessByAge(const AmerMarinePortInput& in) const;
    double rateExcess(const AmerMarinePortInput& in) const;
    double rateLoadingForPeril(const AmerMarinePortInput& in) const;
    double rateLoadingByClass(const AmerMarinePortInput& in) const;
    double rateBrokerageByClass(const AmerMarinePortInput& in) const;
    double rateBrokerageForPeril(const AmerMarinePortInput& in) const;
    double rateLevyByClass(const AmerMarinePortInput& in) const;
    double rateSurchargeForPeril(const AmerMarinePortInput& in) const;
    std::vector<std::string> validate(const AmerMarinePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
