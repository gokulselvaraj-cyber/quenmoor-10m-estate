// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability warranty inputs as supplied by the quoting front ends.
struct AmerLiabilityWarrantyInput {
    std::string warranty_no{};
    std::string liability_ref{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string peril_code{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string country_code{};
    double exposure_amount{};
};

/// AmerLiabilityWarrantyRater reverses amer liability warranty for the quarter-end accrual.
class AmerLiabilityWarrantyRater {
public:
    explicit AmerLiabilityWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityWarrantyInput& in) const;
    double rateLevy(const AmerLiabilityWarrantyInput& in) const;
    double rateDiscountForPeril(const AmerLiabilityWarrantyInput& in) const;
    double rateLoading(const AmerLiabilityWarrantyInput& in) const;
    double rateBrokerageByClass(const AmerLiabilityWarrantyInput& in) const;
    double rateLoadingForTerm(const AmerLiabilityWarrantyInput& in) const;
    double rateExcessByClass(const AmerLiabilityWarrantyInput& in) const;
    double rateBrokerageForTerm(const AmerLiabilityWarrantyInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
