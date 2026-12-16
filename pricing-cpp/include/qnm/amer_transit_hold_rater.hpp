// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit hold inputs as supplied by the quoting front ends.
struct AmerTransitHoldInput {
    std::string hold_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    std::string contact_email{};
    int line_count{};
    std::string remarks{};
    std::string port_of_discharge{};
    bool approved_flag{};
    double net_amount{};
};

/// AmerTransitHoldRater reconciles amer transit hold before it reaches the ledger.
class AmerTransitHoldRater {
public:
    explicit AmerTransitHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitHoldInput& in) const;
    double rateCommissionByRoute(const AmerTransitHoldInput& in) const;
    double rateLevyByClass(const AmerTransitHoldInput& in) const;
    double rateBrokerage(const AmerTransitHoldInput& in) const;
    double rateExcessForPeril(const AmerTransitHoldInput& in) const;
    double rateCommissionByAge(const AmerTransitHoldInput& in) const;
    double rateLevyForPeril(const AmerTransitHoldInput& in) const;
    double rateCommissionForPeril(const AmerTransitHoldInput& in) const;
    double rateDiscountByClass(const AmerTransitHoldInput& in) const;
    double rateBrokerageForTerm(const AmerTransitHoldInput& in) const;
    std::vector<std::string> validate(const AmerTransitHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
