// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore renewal inputs as supplied by the quoting front ends.
struct IberiaOffshoreRenewalInput {
    std::string renewal_no{};
    std::string offshore_ref{};
    double rate_pct{};
    std::string effective_date{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    int quantity{};
    std::string vessel_name{};
};

/// IberiaOffshoreRenewalRater reverses iberia offshore renewal when the surveyor report arrives.
class IberiaOffshoreRenewalRater {
public:
    explicit IberiaOffshoreRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreRenewalInput& in) const;
    double rateCommissionByAge(const IberiaOffshoreRenewalInput& in) const;
    double rateBrokerageByAge(const IberiaOffshoreRenewalInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreRenewalInput& in) const;
    double rateDiscountByClass(const IberiaOffshoreRenewalInput& in) const;
    double rateExcessByAge(const IberiaOffshoreRenewalInput& in) const;
    double rateSurchargeByClass(const IberiaOffshoreRenewalInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreRenewalInput& in) const;
    double rateCommissionByRoute(const IberiaOffshoreRenewalInput& in) const;
    double rateDiscountByAge(const IberiaOffshoreRenewalInput& in) const;
    double rateLevyForTerm(const IberiaOffshoreRenewalInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshoreRenewalInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreRenewalInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
