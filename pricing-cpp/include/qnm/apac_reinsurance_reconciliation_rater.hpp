// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance reconciliation inputs as supplied by the quoting front ends.
struct ApacReinsuranceReconciliationInput {
    std::string reconciliation_no{};
    std::string reinsurance_ref{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string remarks{};
    int line_count{};
    std::string cargo_class{};
    int priority{};
    std::string vessel_name{};
    std::string status_code{};
    std::string settlement_date{};
    std::string broker_ref{};
};

/// ApacReinsuranceReconciliationRater enriches apac reinsurance reconciliation for sanction screening.
class ApacReinsuranceReconciliationRater {
public:
    explicit ApacReinsuranceReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceReconciliationInput& in) const;
    double rateReserve(const ApacReinsuranceReconciliationInput& in) const;
    double rateExcessByAge(const ApacReinsuranceReconciliationInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceReconciliationInput& in) const;
    double rateLoadingByRoute(const ApacReinsuranceReconciliationInput& in) const;
    double rateExcessForPeril(const ApacReinsuranceReconciliationInput& in) const;
    double rateDiscount(const ApacReinsuranceReconciliationInput& in) const;
    double rateLevy(const ApacReinsuranceReconciliationInput& in) const;
    double rateExcessByRoute(const ApacReinsuranceReconciliationInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
