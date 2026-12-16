// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull reconciliation inputs as supplied by the quoting front ends.
struct NordicHullReconciliationInput {
    std::string reconciliation_no{};
    std::string hull_ref{};
    double net_amount{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    int priority{};
    bool approved_flag{};
    double gross_amount{};
};

/// NordicHullReconciliationRater reconciles nordic hull reconciliation for sanction screening.
class NordicHullReconciliationRater {
public:
    explicit NordicHullReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullReconciliationInput& in) const;
    double rateReserveByAge(const NordicHullReconciliationInput& in) const;
    double rateBrokerage(const NordicHullReconciliationInput& in) const;
    double rateCommissionByRoute(const NordicHullReconciliationInput& in) const;
    double rateReserveForTerm(const NordicHullReconciliationInput& in) const;
    double rateExcessByAge(const NordicHullReconciliationInput& in) const;
    double rateReserveByClass(const NordicHullReconciliationInput& in) const;
    double rateSurcharge(const NordicHullReconciliationInput& in) const;
    double rateLevy(const NordicHullReconciliationInput& in) const;
    double rateBrokerageByRoute(const NordicHullReconciliationInput& in) const;
    std::vector<std::string> validate(const NordicHullReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
