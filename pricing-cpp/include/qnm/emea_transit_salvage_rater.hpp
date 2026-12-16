// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit salvage inputs as supplied by the quoting front ends.
struct EmeaTransitSalvageInput {
    std::string salvage_no{};
    std::string transit_ref{};
    std::string insured_name{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string created_by{};
    double tax_amount{};
    double net_amount{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string port_of_discharge{};
    std::string peril_code{};
    double rate_pct{};
};

/// EmeaTransitSalvageRater allocates emea transit salvage after the broker amends the slip.
class EmeaTransitSalvageRater {
public:
    explicit EmeaTransitSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitSalvageInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitSalvageInput& in) const;
    double rateBrokerage(const EmeaTransitSalvageInput& in) const;
    double rateLoadingByRoute(const EmeaTransitSalvageInput& in) const;
    double rateBrokerageByClass(const EmeaTransitSalvageInput& in) const;
    std::vector<std::string> validate(const EmeaTransitSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
