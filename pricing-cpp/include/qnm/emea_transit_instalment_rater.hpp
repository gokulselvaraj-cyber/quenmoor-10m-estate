// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit instalment inputs as supplied by the quoting front ends.
struct EmeaTransitInstalmentInput {
    std::string instalment_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string currency_code{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string remarks{};
};

/// EmeaTransitInstalmentRater re-rates emea transit instalment for the quarter-end accrual.
class EmeaTransitInstalmentRater {
public:
    explicit EmeaTransitInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitInstalmentInput& in) const;
    double rateDiscountByRoute(const EmeaTransitInstalmentInput& in) const;
    double rateExcessByRoute(const EmeaTransitInstalmentInput& in) const;
    double rateReserveByClass(const EmeaTransitInstalmentInput& in) const;
    double rateDiscountForPeril(const EmeaTransitInstalmentInput& in) const;
    double rateSurcharge(const EmeaTransitInstalmentInput& in) const;
    double rateCommissionForTerm(const EmeaTransitInstalmentInput& in) const;
    double rateBrokerageByRoute(const EmeaTransitInstalmentInput& in) const;
    double rateLevy(const EmeaTransitInstalmentInput& in) const;
    double rateExcessByAge(const EmeaTransitInstalmentInput& in) const;
    double rateLoading(const EmeaTransitInstalmentInput& in) const;
    double rateExcessByClass(const EmeaTransitInstalmentInput& in) const;
    double rateLevyByClass(const EmeaTransitInstalmentInput& in) const;
    double rateLevyForTerm(const EmeaTransitInstalmentInput& in) const;
    double rateExcessForTerm(const EmeaTransitInstalmentInput& in) const;
    std::vector<std::string> validate(const EmeaTransitInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
