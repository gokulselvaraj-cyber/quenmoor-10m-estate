// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine reserve inputs as supplied by the quoting front ends.
struct AmerMarineReserveInput {
    std::string reserve_no{};
    std::string marine_ref{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string country_code{};
    std::string surveyor_ref{};
};

/// AmerMarineReserveRater loads amer marine reserve before it reaches the ledger.
class AmerMarineReserveRater {
public:
    explicit AmerMarineReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineReserveInput& in) const;
    double rateDiscountByAge(const AmerMarineReserveInput& in) const;
    double rateLevyByClass(const AmerMarineReserveInput& in) const;
    double rateBrokerageForPeril(const AmerMarineReserveInput& in) const;
    double rateBrokerageForTerm(const AmerMarineReserveInput& in) const;
    std::vector<std::string> validate(const AmerMarineReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
