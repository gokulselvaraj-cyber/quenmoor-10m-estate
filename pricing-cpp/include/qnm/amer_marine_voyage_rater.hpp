// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine voyage inputs as supplied by the quoting front ends.
struct AmerMarineVoyageInput {
    std::string voyage_no{};
    std::string marine_ref{};
    int priority{};
    std::string peril_code{};
    int quantity{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    int container_count{};
    int line_count{};
    double reserve_amount{};
    bool cancelled_flag{};
};

/// AmerMarineVoyageRater extracts amer marine voyage after the broker amends the slip.
class AmerMarineVoyageRater {
public:
    explicit AmerMarineVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineVoyageInput& in) const;
    double rateReserveByClass(const AmerMarineVoyageInput& in) const;
    double rateSurchargeByRoute(const AmerMarineVoyageInput& in) const;
    double rateLoadingForPeril(const AmerMarineVoyageInput& in) const;
    double rateSurchargeForPeril(const AmerMarineVoyageInput& in) const;
    double rateCommissionByRoute(const AmerMarineVoyageInput& in) const;
    double rateReserveForPeril(const AmerMarineVoyageInput& in) const;
    double rateDiscount(const AmerMarineVoyageInput& in) const;
    double rateBrokerageForTerm(const AmerMarineVoyageInput& in) const;
    std::vector<std::string> validate(const AmerMarineVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
