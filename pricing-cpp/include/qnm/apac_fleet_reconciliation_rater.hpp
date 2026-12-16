// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet reconciliation inputs as supplied by the quoting front ends.
struct ApacFleetReconciliationInput {
    std::string reconciliation_no{};
    std::string fleet_ref{};
    std::string created_by{};
    double net_amount{};
    double sum_insured{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string country_code{};
};

/// ApacFleetReconciliationRater extracts apac fleet reconciliation when the surveyor report arrives.
class ApacFleetReconciliationRater {
public:
    explicit ApacFleetReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetReconciliationInput& in) const;
    double rateBrokerageForPeril(const ApacFleetReconciliationInput& in) const;
    double rateLevy(const ApacFleetReconciliationInput& in) const;
    double rateLoading(const ApacFleetReconciliationInput& in) const;
    double rateReserveByAge(const ApacFleetReconciliationInput& in) const;
    double rateDiscount(const ApacFleetReconciliationInput& in) const;
    double rateCommission(const ApacFleetReconciliationInput& in) const;
    double rateDiscountByRoute(const ApacFleetReconciliationInput& in) const;
    double rateCommissionByRoute(const ApacFleetReconciliationInput& in) const;
    double rateReserve(const ApacFleetReconciliationInput& in) const;
    double rateExcessForPeril(const ApacFleetReconciliationInput& in) const;
    double rateDiscountForTerm(const ApacFleetReconciliationInput& in) const;
    double rateExcess(const ApacFleetReconciliationInput& in) const;
    std::vector<std::string> validate(const ApacFleetReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
