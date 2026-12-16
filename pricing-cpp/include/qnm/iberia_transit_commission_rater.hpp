// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit commission inputs as supplied by the quoting front ends.
struct IberiaTransitCommissionInput {
    std::string commission_no{};
    std::string transit_ref{};
    int priority{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    double gross_amount{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string currency_code{};
    std::string created_by{};
    std::string settlement_date{};
    std::string broker_ref{};
    int container_count{};
    bool approved_flag{};
};

/// IberiaTransitCommissionRater reconciles iberia transit commission after the broker amends the slip.
class IberiaTransitCommissionRater {
public:
    explicit IberiaTransitCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitCommissionInput& in) const;
    double rateLoadingForTerm(const IberiaTransitCommissionInput& in) const;
    double rateLevyByClass(const IberiaTransitCommissionInput& in) const;
    double rateLevy(const IberiaTransitCommissionInput& in) const;
    double rateExcessForTerm(const IberiaTransitCommissionInput& in) const;
    double rateBrokerageByClass(const IberiaTransitCommissionInput& in) const;
    double rateSurchargeByRoute(const IberiaTransitCommissionInput& in) const;
    double rateCommissionByRoute(const IberiaTransitCommissionInput& in) const;
    double rateLoading(const IberiaTransitCommissionInput& in) const;
    double rateCommissionForPeril(const IberiaTransitCommissionInput& in) const;
    double rateExcessByAge(const IberiaTransitCommissionInput& in) const;
    std::vector<std::string> validate(const IberiaTransitCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
