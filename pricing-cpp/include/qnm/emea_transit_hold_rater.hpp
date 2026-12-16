// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit hold inputs as supplied by the quoting front ends.
struct EmeaTransitHoldInput {
    std::string hold_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    double rate_pct{};
    double reserve_amount{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string remarks{};
    std::string updated_ts{};
};

/// EmeaTransitHoldRater approves emea transit hold for the claims handler queue.
class EmeaTransitHoldRater {
public:
    explicit EmeaTransitHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitHoldInput& in) const;
    double rateDiscountForPeril(const EmeaTransitHoldInput& in) const;
    double rateBrokerageByClass(const EmeaTransitHoldInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitHoldInput& in) const;
    double rateBrokerageForPeril(const EmeaTransitHoldInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitHoldInput& in) const;
    double rateReserveByRoute(const EmeaTransitHoldInput& in) const;
    double rateDiscountForTerm(const EmeaTransitHoldInput& in) const;
    double rateCommissionByAge(const EmeaTransitHoldInput& in) const;
    double rateSurchargeByClass(const EmeaTransitHoldInput& in) const;
    std::vector<std::string> validate(const EmeaTransitHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
