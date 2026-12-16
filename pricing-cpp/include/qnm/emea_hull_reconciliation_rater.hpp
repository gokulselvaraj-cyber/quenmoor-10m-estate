// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull reconciliation inputs as supplied by the quoting front ends.
struct EmeaHullReconciliationInput {
    std::string reconciliation_no{};
    std::string hull_ref{};
    int quantity{};
    double reserve_amount{};
    std::string expiry_date{};
    std::string remarks{};
    std::string contact_email{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    bool lien_flag{};
};

/// EmeaHullReconciliationRater screens emea hull reconciliation for the nightly close.
class EmeaHullReconciliationRater {
public:
    explicit EmeaHullReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullReconciliationInput& in) const;
    double rateBrokerageByAge(const EmeaHullReconciliationInput& in) const;
    double rateCommission(const EmeaHullReconciliationInput& in) const;
    double rateReserveByClass(const EmeaHullReconciliationInput& in) const;
    double rateSurchargeForTerm(const EmeaHullReconciliationInput& in) const;
    double rateLevyByClass(const EmeaHullReconciliationInput& in) const;
    double rateDiscountByClass(const EmeaHullReconciliationInput& in) const;
    double rateLevyByRoute(const EmeaHullReconciliationInput& in) const;
    std::vector<std::string> validate(const EmeaHullReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
