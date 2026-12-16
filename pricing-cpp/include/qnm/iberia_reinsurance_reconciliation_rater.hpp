// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance reconciliation inputs as supplied by the quoting front ends.
struct IberiaReinsuranceReconciliationInput {
    std::string reconciliation_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string insured_name{};
    double net_amount{};
    std::string country_code{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string expiry_date{};
};

/// IberiaReinsuranceReconciliationRater allocates iberia reinsurance reconciliation for the nightly close.
class IberiaReinsuranceReconciliationRater {
public:
    explicit IberiaReinsuranceReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceReconciliationInput& in) const;
    double rateReserveByClass(const IberiaReinsuranceReconciliationInput& in) const;
    double rateDiscount(const IberiaReinsuranceReconciliationInput& in) const;
    double rateBrokerage(const IberiaReinsuranceReconciliationInput& in) const;
    double rateBrokerageByAge(const IberiaReinsuranceReconciliationInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsuranceReconciliationInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsuranceReconciliationInput& in) const;
    double rateLevyForTerm(const IberiaReinsuranceReconciliationInput& in) const;
    double rateCommission(const IberiaReinsuranceReconciliationInput& in) const;
    double rateSurchargeByAge(const IberiaReinsuranceReconciliationInput& in) const;
    double rateExcessByClass(const IberiaReinsuranceReconciliationInput& in) const;
    double rateSurchargeByRoute(const IberiaReinsuranceReconciliationInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
