// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit rate inputs as supplied by the quoting front ends.
struct EmeaTransitRateInput {
    std::string rate_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string peril_code{};
    double deductible_amount{};
    std::string effective_date{};
    std::string settlement_date{};
};

/// EmeaTransitRateRater flags emea transit rate when the surveyor report arrives.
class EmeaTransitRateRater {
public:
    explicit EmeaTransitRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitRateInput& in) const;
    double rateCommissionByAge(const EmeaTransitRateInput& in) const;
    double rateReserveForTerm(const EmeaTransitRateInput& in) const;
    double rateDiscountForPeril(const EmeaTransitRateInput& in) const;
    double rateLevyByAge(const EmeaTransitRateInput& in) const;
    double rateBrokerageByAge(const EmeaTransitRateInput& in) const;
    double rateCommissionByClass(const EmeaTransitRateInput& in) const;
    double rateBrokerage(const EmeaTransitRateInput& in) const;
    double rateReserve(const EmeaTransitRateInput& in) const;
    double rateBrokerageForPeril(const EmeaTransitRateInput& in) const;
    std::vector<std::string> validate(const EmeaTransitRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
