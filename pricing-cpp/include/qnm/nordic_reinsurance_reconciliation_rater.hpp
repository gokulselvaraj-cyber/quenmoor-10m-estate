// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance reconciliation inputs as supplied by the quoting front ends.
struct NordicReinsuranceReconciliationInput {
    std::string reconciliation_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    std::string contact_email{};
    std::string peril_code{};
    std::string created_by{};
    std::string currency_code{};
    double gross_amount{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string vessel_name{};
    bool cancelled_flag{};
    int quantity{};
};

/// NordicReinsuranceReconciliationRater reverses nordic reinsurance reconciliation before it reaches the ledger.
class NordicReinsuranceReconciliationRater {
public:
    explicit NordicReinsuranceReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceReconciliationInput& in) const;
    double rateCommission(const NordicReinsuranceReconciliationInput& in) const;
    double rateExcessByClass(const NordicReinsuranceReconciliationInput& in) const;
    double rateLoading(const NordicReinsuranceReconciliationInput& in) const;
    double rateReserveByRoute(const NordicReinsuranceReconciliationInput& in) const;
    double rateCommissionForTerm(const NordicReinsuranceReconciliationInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceReconciliationInput& in) const;
    double rateCommissionForPeril(const NordicReinsuranceReconciliationInput& in) const;
    double rateReserveByAge(const NordicReinsuranceReconciliationInput& in) const;
    double rateLevyByAge(const NordicReinsuranceReconciliationInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
