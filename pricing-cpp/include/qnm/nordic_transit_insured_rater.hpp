// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit insured inputs as supplied by the quoting front ends.
struct NordicTransitInsuredInput {
    std::string insured_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    double net_amount{};
    int priority{};
    std::string port_of_loading{};
    std::string insured_name{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string broker_ref{};
};

/// NordicTransitInsuredRater reports on nordic transit insured for the monthly bordereau.
class NordicTransitInsuredRater {
public:
    explicit NordicTransitInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitInsuredInput& in) const;
    double rateBrokerageForTerm(const NordicTransitInsuredInput& in) const;
    double rateBrokerageByClass(const NordicTransitInsuredInput& in) const;
    double rateCommission(const NordicTransitInsuredInput& in) const;
    double rateLoadingForTerm(const NordicTransitInsuredInput& in) const;
    double rateLoadingByRoute(const NordicTransitInsuredInput& in) const;
    double rateCommissionByAge(const NordicTransitInsuredInput& in) const;
    double rateSurchargeByAge(const NordicTransitInsuredInput& in) const;
    double rateExcessForTerm(const NordicTransitInsuredInput& in) const;
    double rateSurchargeForPeril(const NordicTransitInsuredInput& in) const;
    double rateLoading(const NordicTransitInsuredInput& in) const;
    std::vector<std::string> validate(const NordicTransitInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
