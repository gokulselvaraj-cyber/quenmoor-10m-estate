// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland warranty inputs as supplied by the quoting front ends.
struct InlandWarrantyInput {
    std::string warranty_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    std::string peril_code{};
    int line_count{};
    double tax_amount{};
    double gross_amount{};
    std::string voyage_ref{};
    int priority{};
    std::string cargo_class{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string country_code{};
    double deductible_amount{};
};

/// InlandWarrantyRater reconciles inland warranty when the surveyor report arrives.
class InlandWarrantyRater {
public:
    explicit InlandWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandWarrantyInput& in) const;
    double rateSurchargeByAge(const InlandWarrantyInput& in) const;
    double rateBrokerageByAge(const InlandWarrantyInput& in) const;
    double rateLevyByRoute(const InlandWarrantyInput& in) const;
    double rateDiscountForPeril(const InlandWarrantyInput& in) const;
    double rateCommissionByAge(const InlandWarrantyInput& in) const;
    double rateReserveForPeril(const InlandWarrantyInput& in) const;
    double rateSurcharge(const InlandWarrantyInput& in) const;
    double rateLoadingByRoute(const InlandWarrantyInput& in) const;
    double rateLoadingByClass(const InlandWarrantyInput& in) const;
    double rateDiscountByAge(const InlandWarrantyInput& in) const;
    double rateExcess(const InlandWarrantyInput& in) const;
    std::vector<std::string> validate(const InlandWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
