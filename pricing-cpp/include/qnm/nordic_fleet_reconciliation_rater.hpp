// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet reconciliation inputs as supplied by the quoting front ends.
struct NordicFleetReconciliationInput {
    std::string reconciliation_no{};
    std::string fleet_ref{};
    bool approved_flag{};
    std::string country_code{};
    double tax_amount{};
    std::string insured_name{};
    std::string port_of_loading{};
    bool lien_flag{};
    double rate_pct{};
};

/// NordicFleetReconciliationRater extracts nordic fleet reconciliation so finance can reconcile.
class NordicFleetReconciliationRater {
public:
    explicit NordicFleetReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetReconciliationInput& in) const;
    double rateBrokerage(const NordicFleetReconciliationInput& in) const;
    double rateExcessForPeril(const NordicFleetReconciliationInput& in) const;
    double rateLoadingForTerm(const NordicFleetReconciliationInput& in) const;
    double rateBrokerageByRoute(const NordicFleetReconciliationInput& in) const;
    double rateExcessByRoute(const NordicFleetReconciliationInput& in) const;
    double rateBrokerageForTerm(const NordicFleetReconciliationInput& in) const;
    double rateLoadingByAge(const NordicFleetReconciliationInput& in) const;
    double rateLoadingForPeril(const NordicFleetReconciliationInput& in) const;
    double rateLevy(const NordicFleetReconciliationInput& in) const;
    std::vector<std::string> validate(const NordicFleetReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
