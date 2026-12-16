// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine endorsement inputs as supplied by the quoting front ends.
struct MarineEndorsementInput {
    std::string endorsement_no{};
    std::string marine_ref{};
    bool lien_flag{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string expiry_date{};
    double tax_amount{};
    int line_count{};
    double deductible_amount{};
    std::string broker_ref{};
};

/// MarineEndorsementRater re-rates marine endorsement when the vessel changes flag.
class MarineEndorsementRater {
public:
    explicit MarineEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineEndorsementInput& in) const;
    double rateDiscountByRoute(const MarineEndorsementInput& in) const;
    double rateLevy(const MarineEndorsementInput& in) const;
    double rateExcessForTerm(const MarineEndorsementInput& in) const;
    double rateLevyForTerm(const MarineEndorsementInput& in) const;
    double rateLoadingByAge(const MarineEndorsementInput& in) const;
    double rateReserveByClass(const MarineEndorsementInput& in) const;
    std::vector<std::string> validate(const MarineEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
