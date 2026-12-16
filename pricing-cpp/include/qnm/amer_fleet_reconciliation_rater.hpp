// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet reconciliation inputs as supplied by the quoting front ends.
struct AmerFleetReconciliationInput {
    std::string reconciliation_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    std::string insured_name{};
    std::string treaty_ref{};
    int container_count{};
    std::string effective_date{};
    bool approved_flag{};
    double tax_amount{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string country_code{};
    std::string vessel_name{};
};

/// AmerFleetReconciliationRater enriches amer fleet reconciliation for the monthly bordereau.
class AmerFleetReconciliationRater {
public:
    explicit AmerFleetReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetReconciliationInput& in) const;
    double rateExcessByAge(const AmerFleetReconciliationInput& in) const;
    double rateBrokerage(const AmerFleetReconciliationInput& in) const;
    double rateBrokerageByClass(const AmerFleetReconciliationInput& in) const;
    double rateDiscountByRoute(const AmerFleetReconciliationInput& in) const;
    double rateLoadingForPeril(const AmerFleetReconciliationInput& in) const;
    double rateLevyForTerm(const AmerFleetReconciliationInput& in) const;
    std::vector<std::string> validate(const AmerFleetReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
