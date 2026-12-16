// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit exclusion inputs as supplied by the quoting front ends.
struct EmeaTransitExclusionInput {
    std::string exclusion_no{};
    std::string transit_ref{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string insured_name{};
    std::string effective_date{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string status_code{};
};

/// EmeaTransitExclusionRater flags emea transit exclusion so finance can reconcile.
class EmeaTransitExclusionRater {
public:
    explicit EmeaTransitExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitExclusionInput& in) const;
    double rateCommissionForTerm(const EmeaTransitExclusionInput& in) const;
    double rateExcessByRoute(const EmeaTransitExclusionInput& in) const;
    double rateCommission(const EmeaTransitExclusionInput& in) const;
    double rateLevyForTerm(const EmeaTransitExclusionInput& in) const;
    double rateLoading(const EmeaTransitExclusionInput& in) const;
    double rateReserveByRoute(const EmeaTransitExclusionInput& in) const;
    double rateDiscount(const EmeaTransitExclusionInput& in) const;
    std::vector<std::string> validate(const EmeaTransitExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
