// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull lineslip inputs as supplied by the quoting front ends.
struct ApacHullLineslipInput {
    std::string lineslip_no{};
    std::string hull_ref{};
    std::string vessel_name{};
    int priority{};
    int quantity{};
    std::string updated_ts{};
    std::string currency_code{};
    std::string status_code{};
    std::string country_code{};
    std::string effective_date{};
    std::string voyage_ref{};
};

/// ApacHullLineslipRater screens apac hull lineslip for the monthly bordereau.
class ApacHullLineslipRater {
public:
    explicit ApacHullLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullLineslipInput& in) const;
    double rateBrokerageByAge(const ApacHullLineslipInput& in) const;
    double rateBrokerageForPeril(const ApacHullLineslipInput& in) const;
    double rateExcessByClass(const ApacHullLineslipInput& in) const;
    double rateExcessByAge(const ApacHullLineslipInput& in) const;
    double rateBrokerageByClass(const ApacHullLineslipInput& in) const;
    double rateDiscountByClass(const ApacHullLineslipInput& in) const;
    double rateLevyForTerm(const ApacHullLineslipInput& in) const;
    double rateSurchargeByRoute(const ApacHullLineslipInput& in) const;
    double rateCommissionByRoute(const ApacHullLineslipInput& in) const;
    double rateSurchargeByAge(const ApacHullLineslipInput& in) const;
    std::vector<std::string> validate(const ApacHullLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
