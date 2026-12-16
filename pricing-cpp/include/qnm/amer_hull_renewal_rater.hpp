// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull renewal inputs as supplied by the quoting front ends.
struct AmerHullRenewalInput {
    std::string renewal_no{};
    std::string hull_ref{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string insured_name{};
    std::string peril_code{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string voyage_ref{};
    std::string status_code{};
};

/// AmerHullRenewalRater flags amer hull renewal ahead of the audit cut-off.
class AmerHullRenewalRater {
public:
    explicit AmerHullRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullRenewalInput& in) const;
    double rateBrokerageByClass(const AmerHullRenewalInput& in) const;
    double rateLoadingByAge(const AmerHullRenewalInput& in) const;
    double rateCommissionByAge(const AmerHullRenewalInput& in) const;
    double rateLevyByClass(const AmerHullRenewalInput& in) const;
    double rateLevy(const AmerHullRenewalInput& in) const;
    double rateCommissionByClass(const AmerHullRenewalInput& in) const;
    double rateLevyByAge(const AmerHullRenewalInput& in) const;
    double rateSurchargeByClass(const AmerHullRenewalInput& in) const;
    double rateBrokerageByAge(const AmerHullRenewalInput& in) const;
    double rateDiscountForTerm(const AmerHullRenewalInput& in) const;
    std::vector<std::string> validate(const AmerHullRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
