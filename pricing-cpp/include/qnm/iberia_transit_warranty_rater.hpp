// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit warranty inputs as supplied by the quoting front ends.
struct IberiaTransitWarrantyInput {
    std::string warranty_no{};
    std::string transit_ref{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string settlement_date{};
    bool lien_flag{};
    int priority{};
    double sum_insured{};
    std::string created_by{};
    double gross_amount{};
};

/// IberiaTransitWarrantyRater allocates iberia transit warranty for the nightly close.
class IberiaTransitWarrantyRater {
public:
    explicit IberiaTransitWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitWarrantyInput& in) const;
    double rateReserveForPeril(const IberiaTransitWarrantyInput& in) const;
    double rateExcessByRoute(const IberiaTransitWarrantyInput& in) const;
    double rateDiscountForPeril(const IberiaTransitWarrantyInput& in) const;
    double rateBrokerageByAge(const IberiaTransitWarrantyInput& in) const;
    double rateLoading(const IberiaTransitWarrantyInput& in) const;
    double rateDiscountByClass(const IberiaTransitWarrantyInput& in) const;
    double rateLoadingByAge(const IberiaTransitWarrantyInput& in) const;
    double rateCommissionByRoute(const IberiaTransitWarrantyInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitWarrantyInput& in) const;
    double rateCommissionForPeril(const IberiaTransitWarrantyInput& in) const;
    double rateDiscount(const IberiaTransitWarrantyInput& in) const;
    double rateLevyByRoute(const IberiaTransitWarrantyInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitWarrantyInput& in) const;
    double rateLevyByAge(const IberiaTransitWarrantyInput& in) const;
    std::vector<std::string> validate(const IberiaTransitWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
