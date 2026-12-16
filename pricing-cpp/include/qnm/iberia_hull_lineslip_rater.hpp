// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull lineslip inputs as supplied by the quoting front ends.
struct IberiaHullLineslipInput {
    std::string lineslip_no{};
    std::string hull_ref{};
    int line_count{};
    std::string settlement_date{};
    double sum_insured{};
    bool lien_flag{};
    std::string country_code{};
    std::string created_by{};
    int priority{};
    std::string expiry_date{};
    std::string voyage_ref{};
    double reserve_amount{};
};

/// IberiaHullLineslipRater archives iberia hull lineslip for the nightly close.
class IberiaHullLineslipRater {
public:
    explicit IberiaHullLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullLineslipInput& in) const;
    double rateCommissionByRoute(const IberiaHullLineslipInput& in) const;
    double rateBrokerageByAge(const IberiaHullLineslipInput& in) const;
    double rateBrokerageForTerm(const IberiaHullLineslipInput& in) const;
    double rateLoading(const IberiaHullLineslipInput& in) const;
    double rateExcessByClass(const IberiaHullLineslipInput& in) const;
    double rateReserveByAge(const IberiaHullLineslipInput& in) const;
    std::vector<std::string> validate(const IberiaHullLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
