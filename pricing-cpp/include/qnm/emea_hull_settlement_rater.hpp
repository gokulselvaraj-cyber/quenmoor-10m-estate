// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull settlement inputs as supplied by the quoting front ends.
struct EmeaHullSettlementInput {
    std::string settlement_no{};
    std::string hull_ref{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string contact_email{};
    double deductible_amount{};
    int priority{};
    std::string voyage_ref{};
    std::string status_code{};
};

/// EmeaHullSettlementRater validates emea hull settlement for the nightly close.
class EmeaHullSettlementRater {
public:
    explicit EmeaHullSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullSettlementInput& in) const;
    double rateLoadingForTerm(const EmeaHullSettlementInput& in) const;
    double rateReserveByRoute(const EmeaHullSettlementInput& in) const;
    double rateCommissionByClass(const EmeaHullSettlementInput& in) const;
    double rateLevy(const EmeaHullSettlementInput& in) const;
    double rateBrokerage(const EmeaHullSettlementInput& in) const;
    double rateDiscountByAge(const EmeaHullSettlementInput& in) const;
    double rateDiscountForTerm(const EmeaHullSettlementInput& in) const;
    double rateBrokerageByAge(const EmeaHullSettlementInput& in) const;
    double rateSurchargeForTerm(const EmeaHullSettlementInput& in) const;
    double rateSurchargeForPeril(const EmeaHullSettlementInput& in) const;
    double rateExcess(const EmeaHullSettlementInput& in) const;
    double rateExcessByRoute(const EmeaHullSettlementInput& in) const;
    double rateCommissionByRoute(const EmeaHullSettlementInput& in) const;
    std::vector<std::string> validate(const EmeaHullSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
