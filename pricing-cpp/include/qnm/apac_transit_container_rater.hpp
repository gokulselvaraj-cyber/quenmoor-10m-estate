// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit container inputs as supplied by the quoting front ends.
struct ApacTransitContainerInput {
    std::string container_no{};
    std::string transit_ref{};
    std::string effective_date{};
    std::string currency_code{};
    std::string settlement_date{};
    std::string country_code{};
    std::string remarks{};
    std::string broker_ref{};
    std::string port_of_loading{};
    double gross_weight_kg{};
};

/// ApacTransitContainerRater reconciles apac transit container for the quarter-end accrual.
class ApacTransitContainerRater {
public:
    explicit ApacTransitContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitContainerInput& in) const;
    double rateCommissionForTerm(const ApacTransitContainerInput& in) const;
    double rateLoadingByAge(const ApacTransitContainerInput& in) const;
    double rateLoading(const ApacTransitContainerInput& in) const;
    double rateLoadingForPeril(const ApacTransitContainerInput& in) const;
    double rateDiscount(const ApacTransitContainerInput& in) const;
    double rateSurchargeForPeril(const ApacTransitContainerInput& in) const;
    double rateReserveForPeril(const ApacTransitContainerInput& in) const;
    double rateSurchargeForTerm(const ApacTransitContainerInput& in) const;
    double rateExcessForPeril(const ApacTransitContainerInput& in) const;
    double rateLoadingForTerm(const ApacTransitContainerInput& in) const;
    double rateBrokerageByRoute(const ApacTransitContainerInput& in) const;
    double rateSurchargeByClass(const ApacTransitContainerInput& in) const;
    std::vector<std::string> validate(const ApacTransitContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
