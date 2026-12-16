// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance treaty inputs as supplied by the quoting front ends.
struct AmerReinsuranceTreatyInput {
    std::string treaty_no{};
    std::string reinsurance_ref{};
    int line_count{};
    std::string remarks{};
    std::string insured_name{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string status_code{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string port_of_loading{};
};

/// AmerReinsuranceTreatyRater approves amer reinsurance treaty for the nightly close.
class AmerReinsuranceTreatyRater {
public:
    explicit AmerReinsuranceTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceTreatyInput& in) const;
    double rateReserveByClass(const AmerReinsuranceTreatyInput& in) const;
    double rateReserveByAge(const AmerReinsuranceTreatyInput& in) const;
    double rateBrokerageByAge(const AmerReinsuranceTreatyInput& in) const;
    double rateSurchargeForPeril(const AmerReinsuranceTreatyInput& in) const;
    double rateLevy(const AmerReinsuranceTreatyInput& in) const;
    double rateSurcharge(const AmerReinsuranceTreatyInput& in) const;
    double rateBrokerageByRoute(const AmerReinsuranceTreatyInput& in) const;
    double rateCommissionForPeril(const AmerReinsuranceTreatyInput& in) const;
    double rateCommissionByRoute(const AmerReinsuranceTreatyInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceTreatyInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
