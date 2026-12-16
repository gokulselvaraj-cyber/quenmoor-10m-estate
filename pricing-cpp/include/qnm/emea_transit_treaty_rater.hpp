// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit treaty inputs as supplied by the quoting front ends.
struct EmeaTransitTreatyInput {
    std::string treaty_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    double net_amount{};
    std::string vessel_name{};
    double gross_amount{};
    int priority{};
    std::string peril_code{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string created_ts{};
    double rate_pct{};
};

/// EmeaTransitTreatyRater enriches emea transit treaty after the broker amends the slip.
class EmeaTransitTreatyRater {
public:
    explicit EmeaTransitTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitTreatyInput& in) const;
    double rateCommissionByClass(const EmeaTransitTreatyInput& in) const;
    double rateExcessForPeril(const EmeaTransitTreatyInput& in) const;
    double rateExcessByClass(const EmeaTransitTreatyInput& in) const;
    double rateExcessByAge(const EmeaTransitTreatyInput& in) const;
    double rateLoadingForTerm(const EmeaTransitTreatyInput& in) const;
    double rateCommission(const EmeaTransitTreatyInput& in) const;
    double rateLoadingByRoute(const EmeaTransitTreatyInput& in) const;
    double rateBrokerageByAge(const EmeaTransitTreatyInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitTreatyInput& in) const;
    double rateBrokerageByClass(const EmeaTransitTreatyInput& in) const;
    double rateDiscount(const EmeaTransitTreatyInput& in) const;
    std::vector<std::string> validate(const EmeaTransitTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
