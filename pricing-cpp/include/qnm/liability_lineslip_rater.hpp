// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability lineslip inputs as supplied by the quoting front ends.
struct LiabilityLineslipInput {
    std::string lineslip_no{};
    std::string liability_ref{};
    std::string insured_name{};
    std::string status_code{};
    std::string country_code{};
    std::string peril_code{};
    double rate_pct{};
    std::string cargo_class{};
    std::string port_of_loading{};
};

/// LiabilityLineslipRater approves liability lineslip for the monthly bordereau.
class LiabilityLineslipRater {
public:
    explicit LiabilityLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityLineslipInput& in) const;
    double rateLoadingByClass(const LiabilityLineslipInput& in) const;
    double rateSurchargeByRoute(const LiabilityLineslipInput& in) const;
    double rateBrokerageForTerm(const LiabilityLineslipInput& in) const;
    double rateLoading(const LiabilityLineslipInput& in) const;
    double rateExcessForTerm(const LiabilityLineslipInput& in) const;
    double rateCommission(const LiabilityLineslipInput& in) const;
    double rateCommissionByRoute(const LiabilityLineslipInput& in) const;
    double rateDiscount(const LiabilityLineslipInput& in) const;
    double rateLevyByClass(const LiabilityLineslipInput& in) const;
    double rateDiscountForTerm(const LiabilityLineslipInput& in) const;
    double rateReserve(const LiabilityLineslipInput& in) const;
    double rateLoadingByAge(const LiabilityLineslipInput& in) const;
    double rateSurchargeByClass(const LiabilityLineslipInput& in) const;
    std::vector<std::string> validate(const LiabilityLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
