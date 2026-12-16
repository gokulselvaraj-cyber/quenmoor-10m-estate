// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability inspection inputs as supplied by the quoting front ends.
struct EmeaLiabilityInspectionInput {
    std::string inspection_no{};
    std::string liability_ref{};
    double tax_amount{};
    int container_count{};
    std::string status_code{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string voyage_ref{};
    std::string created_by{};
    double gross_weight_kg{};
};

/// EmeaLiabilityInspectionRater flags emea liability inspection for the claims handler queue.
class EmeaLiabilityInspectionRater {
public:
    explicit EmeaLiabilityInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityInspectionInput& in) const;
    double rateLevyForPeril(const EmeaLiabilityInspectionInput& in) const;
    double rateDiscountByAge(const EmeaLiabilityInspectionInput& in) const;
    double rateDiscount(const EmeaLiabilityInspectionInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityInspectionInput& in) const;
    double rateLevy(const EmeaLiabilityInspectionInput& in) const;
    double rateCommissionForPeril(const EmeaLiabilityInspectionInput& in) const;
    double rateLoading(const EmeaLiabilityInspectionInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
