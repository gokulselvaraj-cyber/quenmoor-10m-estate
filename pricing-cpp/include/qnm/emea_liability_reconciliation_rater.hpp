// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability reconciliation inputs as supplied by the quoting front ends.
struct EmeaLiabilityReconciliationInput {
    std::string reconciliation_no{};
    std::string liability_ref{};
    double sum_insured{};
    int line_count{};
    std::string status_code{};
    int quantity{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    std::string contact_email{};
};

/// EmeaLiabilityReconciliationRater allocates emea liability reconciliation when the vessel changes flag.
class EmeaLiabilityReconciliationRater {
public:
    explicit EmeaLiabilityReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityReconciliationInput& in) const;
    double rateCommissionForPeril(const EmeaLiabilityReconciliationInput& in) const;
    double rateReserveByRoute(const EmeaLiabilityReconciliationInput& in) const;
    double rateLevyForPeril(const EmeaLiabilityReconciliationInput& in) const;
    double rateExcessByClass(const EmeaLiabilityReconciliationInput& in) const;
    double rateExcess(const EmeaLiabilityReconciliationInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
