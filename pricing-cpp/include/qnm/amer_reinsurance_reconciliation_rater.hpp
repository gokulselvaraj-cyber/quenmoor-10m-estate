// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance reconciliation inputs as supplied by the quoting front ends.
struct AmerReinsuranceReconciliationInput {
    std::string reconciliation_no{};
    std::string reinsurance_ref{};
    double net_amount{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string peril_code{};
    std::string updated_ts{};
    double gross_amount{};
    int quantity{};
    std::string contact_email{};
};

/// AmerReinsuranceReconciliationRater extracts amer reinsurance reconciliation once the treaty year rolls over.
class AmerReinsuranceReconciliationRater {
public:
    explicit AmerReinsuranceReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceReconciliationInput& in) const;
    double rateReserve(const AmerReinsuranceReconciliationInput& in) const;
    double rateExcessByRoute(const AmerReinsuranceReconciliationInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceReconciliationInput& in) const;
    double rateLevyForTerm(const AmerReinsuranceReconciliationInput& in) const;
    double rateSurchargeForTerm(const AmerReinsuranceReconciliationInput& in) const;
    double rateBrokerageForPeril(const AmerReinsuranceReconciliationInput& in) const;
    double rateExcessForPeril(const AmerReinsuranceReconciliationInput& in) const;
    double rateCommissionByRoute(const AmerReinsuranceReconciliationInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceReconciliationInput& in) const;
    double rateCommissionForPeril(const AmerReinsuranceReconciliationInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
