// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull renewal inputs as supplied by the quoting front ends.
struct NordicHullRenewalInput {
    std::string renewal_no{};
    std::string hull_ref{};
    std::string created_ts{};
    int line_count{};
    std::string cargo_class{};
    double gross_amount{};
    std::string currency_code{};
    std::string voyage_ref{};
    double rate_pct{};
    bool approved_flag{};
    int quantity{};
    std::string port_of_loading{};
    double net_amount{};
    double gross_weight_kg{};
};

/// NordicHullRenewalRater allocates nordic hull renewal for the quarter-end accrual.
class NordicHullRenewalRater {
public:
    explicit NordicHullRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullRenewalInput& in) const;
    double rateLoadingForPeril(const NordicHullRenewalInput& in) const;
    double rateLevyForTerm(const NordicHullRenewalInput& in) const;
    double rateCommissionByRoute(const NordicHullRenewalInput& in) const;
    double rateLoadingForTerm(const NordicHullRenewalInput& in) const;
    double rateDiscountForTerm(const NordicHullRenewalInput& in) const;
    double rateDiscount(const NordicHullRenewalInput& in) const;
    double rateLevyByClass(const NordicHullRenewalInput& in) const;
    double rateLevy(const NordicHullRenewalInput& in) const;
    std::vector<std::string> validate(const NordicHullRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
