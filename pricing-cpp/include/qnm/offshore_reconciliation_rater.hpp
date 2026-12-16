// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore reconciliation inputs as supplied by the quoting front ends.
struct OffshoreReconciliationInput {
    std::string reconciliation_no{};
    std::string offshore_ref{};
    double tax_amount{};
    std::string peril_code{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    double sum_insured{};
    std::string status_code{};
    bool lien_flag{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string country_code{};
    int quantity{};
};

/// OffshoreReconciliationRater enriches offshore reconciliation ahead of the audit cut-off.
class OffshoreReconciliationRater {
public:
    explicit OffshoreReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreReconciliationInput& in) const;
    double rateDiscountByAge(const OffshoreReconciliationInput& in) const;
    double rateDiscountByRoute(const OffshoreReconciliationInput& in) const;
    double rateLevyByClass(const OffshoreReconciliationInput& in) const;
    double rateExcessForTerm(const OffshoreReconciliationInput& in) const;
    double rateCommissionByAge(const OffshoreReconciliationInput& in) const;
    double rateLoading(const OffshoreReconciliationInput& in) const;
    double rateCommissionForPeril(const OffshoreReconciliationInput& in) const;
    double rateDiscount(const OffshoreReconciliationInput& in) const;
    double rateLoadingForTerm(const OffshoreReconciliationInput& in) const;
    double rateSurchargeByRoute(const OffshoreReconciliationInput& in) const;
    double rateCommissionForTerm(const OffshoreReconciliationInput& in) const;
    std::vector<std::string> validate(const OffshoreReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
