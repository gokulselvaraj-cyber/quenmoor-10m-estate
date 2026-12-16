// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage warranty inputs as supplied by the quoting front ends.
struct ApacStorageWarrantyInput {
    std::string warranty_no{};
    std::string storage_ref{};
    double tax_amount{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string currency_code{};
    double reserve_amount{};
    double gross_weight_kg{};
    std::string peril_code{};
    int line_count{};
    std::string contact_email{};
};

/// ApacStorageWarrantyRater archives apac storage warranty so finance can reconcile.
class ApacStorageWarrantyRater {
public:
    explicit ApacStorageWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageWarrantyInput& in) const;
    double rateBrokerageByRoute(const ApacStorageWarrantyInput& in) const;
    double rateDiscountByClass(const ApacStorageWarrantyInput& in) const;
    double rateReserveForTerm(const ApacStorageWarrantyInput& in) const;
    double rateDiscountForPeril(const ApacStorageWarrantyInput& in) const;
    double rateSurchargeForTerm(const ApacStorageWarrantyInput& in) const;
    double rateLevyByClass(const ApacStorageWarrantyInput& in) const;
    double rateLevyForPeril(const ApacStorageWarrantyInput& in) const;
    double rateSurchargeByClass(const ApacStorageWarrantyInput& in) const;
    double rateExcessByRoute(const ApacStorageWarrantyInput& in) const;
    double rateLevyByRoute(const ApacStorageWarrantyInput& in) const;
    double rateCommissionByRoute(const ApacStorageWarrantyInput& in) const;
    double rateExcessByAge(const ApacStorageWarrantyInput& in) const;
    double rateDiscount(const ApacStorageWarrantyInput& in) const;
    double rateLoading(const ApacStorageWarrantyInput& in) const;
    std::vector<std::string> validate(const ApacStorageWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
