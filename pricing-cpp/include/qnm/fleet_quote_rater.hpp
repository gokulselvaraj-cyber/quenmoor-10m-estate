// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet quote inputs as supplied by the quoting front ends.
struct FleetQuoteInput {
    std::string quote_no{};
    std::string fleet_ref{};
    int line_count{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string created_ts{};
    double rate_pct{};
    bool lien_flag{};
    double tax_amount{};
};

/// FleetQuoteRater reconciles fleet quote ahead of the audit cut-off.
class FleetQuoteRater {
public:
    explicit FleetQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetQuoteInput& in) const;
    double rateBrokerageByAge(const FleetQuoteInput& in) const;
    double rateLevyByRoute(const FleetQuoteInput& in) const;
    double rateLevy(const FleetQuoteInput& in) const;
    double rateLevyForTerm(const FleetQuoteInput& in) const;
    std::vector<std::string> validate(const FleetQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
