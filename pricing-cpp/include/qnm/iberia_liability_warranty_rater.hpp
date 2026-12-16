// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability warranty inputs as supplied by the quoting front ends.
struct IberiaLiabilityWarrantyInput {
    std::string warranty_no{};
    std::string liability_ref{};
    std::string settlement_date{};
    int quantity{};
    double tax_amount{};
    std::string peril_code{};
    std::string surveyor_ref{};
    double net_amount{};
    int container_count{};
    std::string status_code{};
    double gross_amount{};
    std::string country_code{};
};

/// IberiaLiabilityWarrantyRater reconciles iberia liability warranty for the nightly close.
class IberiaLiabilityWarrantyRater {
public:
    explicit IberiaLiabilityWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityWarrantyInput& in) const;
    double rateCommissionByRoute(const IberiaLiabilityWarrantyInput& in) const;
    double rateLevyByClass(const IberiaLiabilityWarrantyInput& in) const;
    double rateReserve(const IberiaLiabilityWarrantyInput& in) const;
    double rateLoading(const IberiaLiabilityWarrantyInput& in) const;
    double rateDiscountForTerm(const IberiaLiabilityWarrantyInput& in) const;
    double rateCommission(const IberiaLiabilityWarrantyInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilityWarrantyInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityWarrantyInput& in) const;
    double rateBrokerageByClass(const IberiaLiabilityWarrantyInput& in) const;
    double rateLevy(const IberiaLiabilityWarrantyInput& in) const;
    double rateLoadingByAge(const IberiaLiabilityWarrantyInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
