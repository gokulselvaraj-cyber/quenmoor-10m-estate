// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland warranty inputs as supplied by the quoting front ends.
struct ApacInlandWarrantyInput {
    std::string warranty_no{};
    std::string inland_ref{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string broker_ref{};
    double rate_pct{};
    std::string country_code{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    std::string created_ts{};
};

/// ApacInlandWarrantyRater reconciles apac inland warranty ahead of the audit cut-off.
class ApacInlandWarrantyRater {
public:
    explicit ApacInlandWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandWarrantyInput& in) const;
    double rateSurcharge(const ApacInlandWarrantyInput& in) const;
    double rateCommission(const ApacInlandWarrantyInput& in) const;
    double rateDiscountForPeril(const ApacInlandWarrantyInput& in) const;
    double rateReserveByAge(const ApacInlandWarrantyInput& in) const;
    double rateBrokerageForPeril(const ApacInlandWarrantyInput& in) const;
    double rateExcessByAge(const ApacInlandWarrantyInput& in) const;
    double rateLevy(const ApacInlandWarrantyInput& in) const;
    double rateLoadingByRoute(const ApacInlandWarrantyInput& in) const;
    double rateLoadingForTerm(const ApacInlandWarrantyInput& in) const;
    double rateLoadingByAge(const ApacInlandWarrantyInput& in) const;
    std::vector<std::string> validate(const ApacInlandWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
