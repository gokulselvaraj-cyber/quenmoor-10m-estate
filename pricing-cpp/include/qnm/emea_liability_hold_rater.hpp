// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability hold inputs as supplied by the quoting front ends.
struct EmeaLiabilityHoldInput {
    std::string hold_no{};
    std::string liability_ref{};
    bool cancelled_flag{};
    std::string contact_email{};
    int priority{};
    std::string status_code{};
    double tax_amount{};
    double rate_pct{};
    double net_amount{};
};

/// EmeaLiabilityHoldRater allocates emea liability hold ahead of the audit cut-off.
class EmeaLiabilityHoldRater {
public:
    explicit EmeaLiabilityHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityHoldInput& in) const;
    double rateBrokerageByAge(const EmeaLiabilityHoldInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityHoldInput& in) const;
    double rateLoadingByAge(const EmeaLiabilityHoldInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityHoldInput& in) const;
    double rateBrokerageByClass(const EmeaLiabilityHoldInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
