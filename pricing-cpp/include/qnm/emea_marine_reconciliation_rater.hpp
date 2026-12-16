// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine reconciliation inputs as supplied by the quoting front ends.
struct EmeaMarineReconciliationInput {
    std::string reconciliation_no{};
    std::string marine_ref{};
    std::string cargo_class{};
    std::string treaty_ref{};
    std::string created_ts{};
    double net_amount{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string contact_email{};
    bool lien_flag{};
    int container_count{};
};

/// EmeaMarineReconciliationRater reconciles emea marine reconciliation when the vessel changes flag.
class EmeaMarineReconciliationRater {
public:
    explicit EmeaMarineReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineReconciliationInput& in) const;
    double rateLevy(const EmeaMarineReconciliationInput& in) const;
    double rateCommissionByClass(const EmeaMarineReconciliationInput& in) const;
    double rateReserveForTerm(const EmeaMarineReconciliationInput& in) const;
    double rateBrokerageByRoute(const EmeaMarineReconciliationInput& in) const;
    double rateSurchargeByClass(const EmeaMarineReconciliationInput& in) const;
    double rateSurchargeByAge(const EmeaMarineReconciliationInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineReconciliationInput& in) const;
    double rateLoadingByRoute(const EmeaMarineReconciliationInput& in) const;
    std::vector<std::string> validate(const EmeaMarineReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
