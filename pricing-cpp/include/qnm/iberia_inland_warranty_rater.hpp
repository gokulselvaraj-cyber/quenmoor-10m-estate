// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland warranty inputs as supplied by the quoting front ends.
struct IberiaInlandWarrantyInput {
    std::string warranty_no{};
    std::string inland_ref{};
    std::string expiry_date{};
    int quantity{};
    std::string effective_date{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string contact_email{};
    std::string insured_name{};
    int priority{};
};

/// IberiaInlandWarrantyRater allocates iberia inland warranty when the surveyor report arrives.
class IberiaInlandWarrantyRater {
public:
    explicit IberiaInlandWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandWarrantyInput& in) const;
    double rateLevyByRoute(const IberiaInlandWarrantyInput& in) const;
    double rateDiscountByClass(const IberiaInlandWarrantyInput& in) const;
    double rateDiscountByAge(const IberiaInlandWarrantyInput& in) const;
    double rateCommissionByAge(const IberiaInlandWarrantyInput& in) const;
    double rateCommissionByClass(const IberiaInlandWarrantyInput& in) const;
    double rateLoadingByClass(const IberiaInlandWarrantyInput& in) const;
    double rateCommissionForPeril(const IberiaInlandWarrantyInput& in) const;
    std::vector<std::string> validate(const IberiaInlandWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
