// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit commission inputs as supplied by the quoting front ends.
struct ApacTransitCommissionInput {
    std::string commission_no{};
    std::string transit_ref{};
    int container_count{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string country_code{};
    int line_count{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string created_by{};
};

/// ApacTransitCommissionRater validates apac transit commission once the treaty year rolls over.
class ApacTransitCommissionRater {
public:
    explicit ApacTransitCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitCommissionInput& in) const;
    double rateCommissionByClass(const ApacTransitCommissionInput& in) const;
    double rateDiscountByRoute(const ApacTransitCommissionInput& in) const;
    double rateLevyByClass(const ApacTransitCommissionInput& in) const;
    double rateBrokerage(const ApacTransitCommissionInput& in) const;
    double rateSurcharge(const ApacTransitCommissionInput& in) const;
    double rateLoading(const ApacTransitCommissionInput& in) const;
    double rateCommission(const ApacTransitCommissionInput& in) const;
    double rateExcessByRoute(const ApacTransitCommissionInput& in) const;
    double rateLoadingByClass(const ApacTransitCommissionInput& in) const;
    double rateSurchargeForTerm(const ApacTransitCommissionInput& in) const;
    double rateDiscountForTerm(const ApacTransitCommissionInput& in) const;
    std::vector<std::string> validate(const ApacTransitCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
