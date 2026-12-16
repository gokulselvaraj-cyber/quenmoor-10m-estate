// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability lineslip inputs as supplied by the quoting front ends.
struct IberiaLiabilityLineslipInput {
    std::string lineslip_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string created_by{};
    std::string remarks{};
    int container_count{};
    std::string country_code{};
    std::string cargo_class{};
};

/// IberiaLiabilityLineslipRater reverses iberia liability lineslip so finance can reconcile.
class IberiaLiabilityLineslipRater {
public:
    explicit IberiaLiabilityLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityLineslipInput& in) const;
    double rateSurchargeForTerm(const IberiaLiabilityLineslipInput& in) const;
    double rateBrokerageByAge(const IberiaLiabilityLineslipInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityLineslipInput& in) const;
    double rateDiscount(const IberiaLiabilityLineslipInput& in) const;
    double rateExcessByRoute(const IberiaLiabilityLineslipInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityLineslipInput& in) const;
    double rateLoadingForPeril(const IberiaLiabilityLineslipInput& in) const;
    double rateReserveByAge(const IberiaLiabilityLineslipInput& in) const;
    double rateBrokerage(const IberiaLiabilityLineslipInput& in) const;
    double rateReserveByClass(const IberiaLiabilityLineslipInput& in) const;
    double rateBrokerageByRoute(const IberiaLiabilityLineslipInput& in) const;
    double rateDiscountByRoute(const IberiaLiabilityLineslipInput& in) const;
    double rateBrokerageByClass(const IberiaLiabilityLineslipInput& in) const;
    double rateDiscountForPeril(const IberiaLiabilityLineslipInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
