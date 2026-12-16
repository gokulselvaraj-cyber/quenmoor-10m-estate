// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore container inputs as supplied by the quoting front ends.
struct AmerOffshoreContainerInput {
    std::string container_no{};
    std::string offshore_ref{};
    std::string contact_email{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string currency_code{};
    double sum_insured{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string effective_date{};
};

/// AmerOffshoreContainerRater screens amer offshore container so finance can reconcile.
class AmerOffshoreContainerRater {
public:
    explicit AmerOffshoreContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreContainerInput& in) const;
    double rateDiscountForPeril(const AmerOffshoreContainerInput& in) const;
    double rateLoadingByClass(const AmerOffshoreContainerInput& in) const;
    double rateDiscountByAge(const AmerOffshoreContainerInput& in) const;
    double rateDiscountByRoute(const AmerOffshoreContainerInput& in) const;
    double rateDiscountByClass(const AmerOffshoreContainerInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreContainerInput& in) const;
    double rateExcessForPeril(const AmerOffshoreContainerInput& in) const;
    double rateBrokerage(const AmerOffshoreContainerInput& in) const;
    double rateDiscountForTerm(const AmerOffshoreContainerInput& in) const;
    double rateLoadingForPeril(const AmerOffshoreContainerInput& in) const;
    double rateCommissionForPeril(const AmerOffshoreContainerInput& in) const;
    double rateSurchargeForPeril(const AmerOffshoreContainerInput& in) const;
    double rateExcessByClass(const AmerOffshoreContainerInput& in) const;
    double rateExcessByRoute(const AmerOffshoreContainerInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
