// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland warranty inputs as supplied by the quoting front ends.
struct GulfInlandWarrantyInput {
    std::string warranty_no{};
    std::string inland_ref{};
    std::string contact_email{};
    std::string created_ts{};
    std::string currency_code{};
    double tax_amount{};
    double gross_amount{};
    std::string effective_date{};
    int container_count{};
    bool approved_flag{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string treaty_ref{};
};

/// GulfInlandWarrantyRater approves gulf inland warranty once the treaty year rolls over.
class GulfInlandWarrantyRater {
public:
    explicit GulfInlandWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandWarrantyInput& in) const;
    double rateLoadingByAge(const GulfInlandWarrantyInput& in) const;
    double rateReserveByAge(const GulfInlandWarrantyInput& in) const;
    double rateLevyByClass(const GulfInlandWarrantyInput& in) const;
    double rateDiscountByAge(const GulfInlandWarrantyInput& in) const;
    double rateDiscountByRoute(const GulfInlandWarrantyInput& in) const;
    double rateSurcharge(const GulfInlandWarrantyInput& in) const;
    double rateLevyForTerm(const GulfInlandWarrantyInput& in) const;
    double rateReserve(const GulfInlandWarrantyInput& in) const;
    std::vector<std::string> validate(const GulfInlandWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
