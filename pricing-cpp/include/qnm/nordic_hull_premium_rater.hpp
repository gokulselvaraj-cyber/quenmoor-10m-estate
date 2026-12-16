// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull premium inputs as supplied by the quoting front ends.
struct NordicHullPremiumInput {
    std::string premium_no{};
    std::string hull_ref{};
    std::string status_code{};
    std::string effective_date{};
    double reserve_amount{};
    std::string remarks{};
    int quantity{};
    std::string settlement_date{};
    std::string currency_code{};
};

/// NordicHullPremiumRater loads nordic hull premium ahead of the audit cut-off.
class NordicHullPremiumRater {
public:
    explicit NordicHullPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullPremiumInput& in) const;
    double rateCommissionForTerm(const NordicHullPremiumInput& in) const;
    double rateLevyByRoute(const NordicHullPremiumInput& in) const;
    double rateReserve(const NordicHullPremiumInput& in) const;
    double rateBrokerage(const NordicHullPremiumInput& in) const;
    double rateDiscount(const NordicHullPremiumInput& in) const;
    double rateExcessByAge(const NordicHullPremiumInput& in) const;
    double rateLoadingForPeril(const NordicHullPremiumInput& in) const;
    double rateSurchargeByAge(const NordicHullPremiumInput& in) const;
    double rateCommissionByRoute(const NordicHullPremiumInput& in) const;
    double rateLevyByAge(const NordicHullPremiumInput& in) const;
    double rateCommission(const NordicHullPremiumInput& in) const;
    double rateLoadingForTerm(const NordicHullPremiumInput& in) const;
    double rateBrokerageForTerm(const NordicHullPremiumInput& in) const;
    double rateLevyForTerm(const NordicHullPremiumInput& in) const;
    std::vector<std::string> validate(const NordicHullPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
