// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore warranty inputs as supplied by the quoting front ends.
struct AmerOffshoreWarrantyInput {
    std::string warranty_no{};
    std::string offshore_ref{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string vessel_name{};
    double gross_amount{};
    double rate_pct{};
    std::string contact_email{};
    std::string created_by{};
    std::string currency_code{};
    int quantity{};
};

/// AmerOffshoreWarrantyRater approves amer offshore warranty when the vessel changes flag.
class AmerOffshoreWarrantyRater {
public:
    explicit AmerOffshoreWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreWarrantyInput& in) const;
    double rateLevy(const AmerOffshoreWarrantyInput& in) const;
    double rateLoadingByRoute(const AmerOffshoreWarrantyInput& in) const;
    double rateCommissionForPeril(const AmerOffshoreWarrantyInput& in) const;
    double rateReserveForTerm(const AmerOffshoreWarrantyInput& in) const;
    double rateDiscountByAge(const AmerOffshoreWarrantyInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
