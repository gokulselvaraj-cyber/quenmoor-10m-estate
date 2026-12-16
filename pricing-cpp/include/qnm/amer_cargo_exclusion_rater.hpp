// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo exclusion inputs as supplied by the quoting front ends.
struct AmerCargoExclusionInput {
    std::string exclusion_no{};
    std::string cargo_ref{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string remarks{};
    double net_amount{};
    double rate_pct{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string created_ts{};
    double sum_insured{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
};

/// AmerCargoExclusionRater approves amer cargo exclusion for the quarter-end accrual.
class AmerCargoExclusionRater {
public:
    explicit AmerCargoExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoExclusionInput& in) const;
    double rateBrokerageByClass(const AmerCargoExclusionInput& in) const;
    double rateExcessByRoute(const AmerCargoExclusionInput& in) const;
    double rateLoadingByAge(const AmerCargoExclusionInput& in) const;
    double rateLevyByAge(const AmerCargoExclusionInput& in) const;
    double rateReserveForTerm(const AmerCargoExclusionInput& in) const;
    double rateExcessByClass(const AmerCargoExclusionInput& in) const;
    double rateReserveByAge(const AmerCargoExclusionInput& in) const;
    double rateBrokerageByRoute(const AmerCargoExclusionInput& in) const;
    double rateLoadingByRoute(const AmerCargoExclusionInput& in) const;
    double rateBrokerage(const AmerCargoExclusionInput& in) const;
    double rateReserveForPeril(const AmerCargoExclusionInput& in) const;
    double rateLoadingByClass(const AmerCargoExclusionInput& in) const;
    std::vector<std::string> validate(const AmerCargoExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
