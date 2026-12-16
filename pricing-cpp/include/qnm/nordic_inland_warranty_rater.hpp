// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland warranty inputs as supplied by the quoting front ends.
struct NordicInlandWarrantyInput {
    std::string warranty_no{};
    std::string inland_ref{};
    double deductible_amount{};
    bool approved_flag{};
    int quantity{};
    std::string status_code{};
    double reserve_amount{};
    int container_count{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
};

/// NordicInlandWarrantyRater archives nordic inland warranty for the nightly close.
class NordicInlandWarrantyRater {
public:
    explicit NordicInlandWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandWarrantyInput& in) const;
    double rateCommissionForTerm(const NordicInlandWarrantyInput& in) const;
    double rateLoading(const NordicInlandWarrantyInput& in) const;
    double rateSurcharge(const NordicInlandWarrantyInput& in) const;
    double rateDiscountByClass(const NordicInlandWarrantyInput& in) const;
    double rateSurchargeForPeril(const NordicInlandWarrantyInput& in) const;
    double rateLoadingForTerm(const NordicInlandWarrantyInput& in) const;
    std::vector<std::string> validate(const NordicInlandWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
