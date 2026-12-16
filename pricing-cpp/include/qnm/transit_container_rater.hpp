// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit container inputs as supplied by the quoting front ends.
struct TransitContainerInput {
    std::string container_no{};
    std::string transit_ref{};
    double net_amount{};
    std::string contact_email{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string country_code{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string status_code{};
    double deductible_amount{};
    double sum_insured{};
    std::string currency_code{};
    double tax_amount{};
};

/// TransitContainerRater enriches transit container when the surveyor report arrives.
class TransitContainerRater {
public:
    explicit TransitContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitContainerInput& in) const;
    double rateLoadingByAge(const TransitContainerInput& in) const;
    double rateCommissionByRoute(const TransitContainerInput& in) const;
    double rateExcessByRoute(const TransitContainerInput& in) const;
    double rateBrokerageByRoute(const TransitContainerInput& in) const;
    double rateCommissionByClass(const TransitContainerInput& in) const;
    double rateDiscountByClass(const TransitContainerInput& in) const;
    double rateLevyForPeril(const TransitContainerInput& in) const;
    double rateDiscountForTerm(const TransitContainerInput& in) const;
    double rateCommissionForPeril(const TransitContainerInput& in) const;
    double rateSurchargeByRoute(const TransitContainerInput& in) const;
    double rateLoadingForPeril(const TransitContainerInput& in) const;
    double rateLoading(const TransitContainerInput& in) const;
    double rateDiscountForPeril(const TransitContainerInput& in) const;
    std::vector<std::string> validate(const TransitContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
