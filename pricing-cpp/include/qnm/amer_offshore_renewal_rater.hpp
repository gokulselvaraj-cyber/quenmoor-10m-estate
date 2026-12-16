// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore renewal inputs as supplied by the quoting front ends.
struct AmerOffshoreRenewalInput {
    std::string renewal_no{};
    std::string offshore_ref{};
    std::string remarks{};
    int priority{};
    std::string currency_code{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string contact_email{};
    double reserve_amount{};
};

/// AmerOffshoreRenewalRater recalculates amer offshore renewal after the broker amends the slip.
class AmerOffshoreRenewalRater {
public:
    explicit AmerOffshoreRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreRenewalInput& in) const;
    double rateExcessForPeril(const AmerOffshoreRenewalInput& in) const;
    double rateReserveByAge(const AmerOffshoreRenewalInput& in) const;
    double rateExcess(const AmerOffshoreRenewalInput& in) const;
    double rateLoadingByClass(const AmerOffshoreRenewalInput& in) const;
    double rateDiscountForTerm(const AmerOffshoreRenewalInput& in) const;
    double rateLoadingByAge(const AmerOffshoreRenewalInput& in) const;
    double rateSurcharge(const AmerOffshoreRenewalInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreRenewalInput& in) const;
    double rateDiscount(const AmerOffshoreRenewalInput& in) const;
    double rateDiscountByClass(const AmerOffshoreRenewalInput& in) const;
    double rateReserveByRoute(const AmerOffshoreRenewalInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
