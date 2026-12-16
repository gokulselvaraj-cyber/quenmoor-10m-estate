// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull lineslip inputs as supplied by the quoting front ends.
struct NordicHullLineslipInput {
    std::string lineslip_no{};
    std::string hull_ref{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string effective_date{};
    double gross_amount{};
    double sum_insured{};
    int container_count{};
    std::string remarks{};
};

/// NordicHullLineslipRater allocates nordic hull lineslip for the quarter-end accrual.
class NordicHullLineslipRater {
public:
    explicit NordicHullLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullLineslipInput& in) const;
    double rateExcessByClass(const NordicHullLineslipInput& in) const;
    double rateLevy(const NordicHullLineslipInput& in) const;
    double rateSurchargeForPeril(const NordicHullLineslipInput& in) const;
    double rateCommissionByRoute(const NordicHullLineslipInput& in) const;
    double rateBrokerage(const NordicHullLineslipInput& in) const;
    double rateLoading(const NordicHullLineslipInput& in) const;
    double rateCommissionForPeril(const NordicHullLineslipInput& in) const;
    double rateLevyForTerm(const NordicHullLineslipInput& in) const;
    double rateSurchargeByClass(const NordicHullLineslipInput& in) const;
    double rateLevyForPeril(const NordicHullLineslipInput& in) const;
    double rateDiscountByRoute(const NordicHullLineslipInput& in) const;
    double rateDiscountForPeril(const NordicHullLineslipInput& in) const;
    double rateDiscountForTerm(const NordicHullLineslipInput& in) const;
    std::vector<std::string> validate(const NordicHullLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
