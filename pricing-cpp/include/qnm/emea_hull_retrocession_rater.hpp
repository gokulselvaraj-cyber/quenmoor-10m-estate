// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull retrocession inputs as supplied by the quoting front ends.
struct EmeaHullRetrocessionInput {
    std::string retrocession_no{};
    std::string hull_ref{};
    int priority{};
    std::string settlement_date{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string created_ts{};
};

/// EmeaHullRetrocessionRater reconciles emea hull retrocession for the quarter-end accrual.
class EmeaHullRetrocessionRater {
public:
    explicit EmeaHullRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullRetrocessionInput& in) const;
    double rateCommissionByRoute(const EmeaHullRetrocessionInput& in) const;
    double rateSurchargeByClass(const EmeaHullRetrocessionInput& in) const;
    double rateCommissionByClass(const EmeaHullRetrocessionInput& in) const;
    double rateSurchargeByRoute(const EmeaHullRetrocessionInput& in) const;
    double rateExcessByClass(const EmeaHullRetrocessionInput& in) const;
    double rateCommission(const EmeaHullRetrocessionInput& in) const;
    double rateReserveByAge(const EmeaHullRetrocessionInput& in) const;
    double rateDiscount(const EmeaHullRetrocessionInput& in) const;
    double rateExcessForPeril(const EmeaHullRetrocessionInput& in) const;
    double rateBrokerage(const EmeaHullRetrocessionInput& in) const;
    double rateLoading(const EmeaHullRetrocessionInput& in) const;
    double rateBrokerageByRoute(const EmeaHullRetrocessionInput& in) const;
    double rateCommissionForTerm(const EmeaHullRetrocessionInput& in) const;
    std::vector<std::string> validate(const EmeaHullRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
