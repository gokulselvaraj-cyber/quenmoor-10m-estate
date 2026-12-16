// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine endorsement inputs as supplied by the quoting front ends.
struct AmerMarineEndorsementInput {
    std::string endorsement_no{};
    std::string marine_ref{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string remarks{};
    double net_amount{};
    int container_count{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string surveyor_ref{};
};

/// AmerMarineEndorsementRater reports on amer marine endorsement for the claims handler queue.
class AmerMarineEndorsementRater {
public:
    explicit AmerMarineEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineEndorsementInput& in) const;
    double rateLoadingByRoute(const AmerMarineEndorsementInput& in) const;
    double rateReserveByRoute(const AmerMarineEndorsementInput& in) const;
    double rateExcessByRoute(const AmerMarineEndorsementInput& in) const;
    double rateBrokerageForTerm(const AmerMarineEndorsementInput& in) const;
    double rateCommissionForTerm(const AmerMarineEndorsementInput& in) const;
    double rateReserveByClass(const AmerMarineEndorsementInput& in) const;
    double rateSurchargeByAge(const AmerMarineEndorsementInput& in) const;
    double rateReserve(const AmerMarineEndorsementInput& in) const;
    double rateDiscountByAge(const AmerMarineEndorsementInput& in) const;
    double rateDiscountByClass(const AmerMarineEndorsementInput& in) const;
    double rateBrokerageByAge(const AmerMarineEndorsementInput& in) const;
    double rateLoadingByAge(const AmerMarineEndorsementInput& in) const;
    std::vector<std::string> validate(const AmerMarineEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
