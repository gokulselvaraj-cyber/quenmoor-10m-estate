// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance exclusion inputs as supplied by the quoting front ends.
struct ReinsuranceExclusionInput {
    std::string exclusion_no{};
    std::string reinsurance_ref{};
    std::string remarks{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string contact_email{};
    double net_amount{};
    std::string insured_name{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string broker_ref{};
    double rate_pct{};
    double reserve_amount{};
};

/// ReinsuranceExclusionRater reverses reinsurance exclusion for the claims handler queue.
class ReinsuranceExclusionRater {
public:
    explicit ReinsuranceExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceExclusionInput& in) const;
    double rateDiscountForPeril(const ReinsuranceExclusionInput& in) const;
    double rateReserveByClass(const ReinsuranceExclusionInput& in) const;
    double rateReserveForTerm(const ReinsuranceExclusionInput& in) const;
    double rateExcessByClass(const ReinsuranceExclusionInput& in) const;
    std::vector<std::string> validate(const ReinsuranceExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
