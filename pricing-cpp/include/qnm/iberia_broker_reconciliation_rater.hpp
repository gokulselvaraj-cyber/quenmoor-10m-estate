// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker reconciliation inputs as supplied by the quoting front ends.
struct IberiaBrokerReconciliationInput {
    std::string reconciliation_no{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string country_code{};
    std::string created_ts{};
    std::string created_by{};
    int quantity{};
};

/// IberiaBrokerReconciliationRater recalculates iberia broker reconciliation ahead of the audit cut-off.
class IberiaBrokerReconciliationRater {
public:
    explicit IberiaBrokerReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerReconciliationInput& in) const;
    double rateLevyForTerm(const IberiaBrokerReconciliationInput& in) const;
    double rateLevy(const IberiaBrokerReconciliationInput& in) const;
    double rateBrokerageForTerm(const IberiaBrokerReconciliationInput& in) const;
    double rateLoadingByAge(const IberiaBrokerReconciliationInput& in) const;
    double rateCommissionByAge(const IberiaBrokerReconciliationInput& in) const;
    double rateSurchargeByAge(const IberiaBrokerReconciliationInput& in) const;
    double rateLevyByClass(const IberiaBrokerReconciliationInput& in) const;
    double rateLoadingForTerm(const IberiaBrokerReconciliationInput& in) const;
    double rateCommissionForPeril(const IberiaBrokerReconciliationInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
