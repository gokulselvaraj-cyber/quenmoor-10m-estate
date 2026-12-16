// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability warranty inputs as supplied by the quoting front ends.
struct NordicLiabilityWarrantyInput {
    std::string warranty_no{};
    std::string liability_ref{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string remarks{};
    std::string port_of_loading{};
    int line_count{};
    std::string created_ts{};
    std::string expiry_date{};
};

/// NordicLiabilityWarrantyRater validates nordic liability warranty after the broker amends the slip.
class NordicLiabilityWarrantyRater {
public:
    explicit NordicLiabilityWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityWarrantyInput& in) const;
    double rateCommissionForTerm(const NordicLiabilityWarrantyInput& in) const;
    double rateCommissionByClass(const NordicLiabilityWarrantyInput& in) const;
    double rateDiscountForPeril(const NordicLiabilityWarrantyInput& in) const;
    double rateLoadingByAge(const NordicLiabilityWarrantyInput& in) const;
    double rateLoadingForPeril(const NordicLiabilityWarrantyInput& in) const;
    double rateLoadingForTerm(const NordicLiabilityWarrantyInput& in) const;
    double rateDiscountByAge(const NordicLiabilityWarrantyInput& in) const;
    double rateExcessByAge(const NordicLiabilityWarrantyInput& in) const;
    double rateDiscountByClass(const NordicLiabilityWarrantyInput& in) const;
    double rateDiscount(const NordicLiabilityWarrantyInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityWarrantyInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
