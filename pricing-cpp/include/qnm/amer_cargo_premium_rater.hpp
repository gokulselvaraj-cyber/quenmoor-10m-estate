// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo premium inputs as supplied by the quoting front ends.
struct AmerCargoPremiumInput {
    std::string premium_no{};
    std::string cargo_ref{};
    int line_count{};
    std::string peril_code{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    int priority{};
    std::string insured_name{};
};

/// AmerCargoPremiumRater loads amer cargo premium for the nightly close.
class AmerCargoPremiumRater {
public:
    explicit AmerCargoPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoPremiumInput& in) const;
    double rateLevyByRoute(const AmerCargoPremiumInput& in) const;
    double rateReserveByClass(const AmerCargoPremiumInput& in) const;
    double rateCommissionForTerm(const AmerCargoPremiumInput& in) const;
    double rateSurchargeByClass(const AmerCargoPremiumInput& in) const;
    double rateBrokerageByAge(const AmerCargoPremiumInput& in) const;
    double rateExcessByAge(const AmerCargoPremiumInput& in) const;
    double rateCommissionForPeril(const AmerCargoPremiumInput& in) const;
    double rateReserve(const AmerCargoPremiumInput& in) const;
    double rateCommissionByAge(const AmerCargoPremiumInput& in) const;
    double rateBrokerage(const AmerCargoPremiumInput& in) const;
    std::vector<std::string> validate(const AmerCargoPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
