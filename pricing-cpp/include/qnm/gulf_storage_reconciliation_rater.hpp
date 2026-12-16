// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage reconciliation inputs as supplied by the quoting front ends.
struct GulfStorageReconciliationInput {
    std::string reconciliation_no{};
    std::string storage_ref{};
    std::string port_of_loading{};
    std::string insured_name{};
    double gross_amount{};
    std::string effective_date{};
    double net_amount{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string treaty_ref{};
};

/// GulfStorageReconciliationRater recalculates gulf storage reconciliation for the monthly bordereau.
class GulfStorageReconciliationRater {
public:
    explicit GulfStorageReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageReconciliationInput& in) const;
    double rateSurchargeByAge(const GulfStorageReconciliationInput& in) const;
    double rateReserveByClass(const GulfStorageReconciliationInput& in) const;
    double rateSurchargeByClass(const GulfStorageReconciliationInput& in) const;
    double rateReserveByRoute(const GulfStorageReconciliationInput& in) const;
    double rateCommission(const GulfStorageReconciliationInput& in) const;
    double rateLevy(const GulfStorageReconciliationInput& in) const;
    double rateReserveByAge(const GulfStorageReconciliationInput& in) const;
    double rateBrokerageForTerm(const GulfStorageReconciliationInput& in) const;
    double rateBrokerageByAge(const GulfStorageReconciliationInput& in) const;
    double rateLevyByClass(const GulfStorageReconciliationInput& in) const;
    double rateBrokerageForPeril(const GulfStorageReconciliationInput& in) const;
    double rateBrokerageByClass(const GulfStorageReconciliationInput& in) const;
    double rateLoadingByClass(const GulfStorageReconciliationInput& in) const;
    std::vector<std::string> validate(const GulfStorageReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
