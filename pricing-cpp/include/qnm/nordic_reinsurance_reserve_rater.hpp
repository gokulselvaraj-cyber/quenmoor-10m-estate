// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance reserve inputs as supplied by the quoting front ends.
struct NordicReinsuranceReserveInput {
    std::string reserve_no{};
    std::string reinsurance_ref{};
    double sum_insured{};
    double net_amount{};
    int quantity{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string cargo_class{};
    std::string created_by{};
};

/// NordicReinsuranceReserveRater allocates nordic reinsurance reserve for sanction screening.
class NordicReinsuranceReserveRater {
public:
    explicit NordicReinsuranceReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceReserveInput& in) const;
    double rateBrokerage(const NordicReinsuranceReserveInput& in) const;
    double rateReserveByRoute(const NordicReinsuranceReserveInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceReserveInput& in) const;
    double rateBrokerageForTerm(const NordicReinsuranceReserveInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceReserveInput& in) const;
    double rateLevyByClass(const NordicReinsuranceReserveInput& in) const;
    double rateExcess(const NordicReinsuranceReserveInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceReserveInput& in) const;
    double rateReserve(const NordicReinsuranceReserveInput& in) const;
    double rateLoadingForTerm(const NordicReinsuranceReserveInput& in) const;
    double rateSurchargeForPeril(const NordicReinsuranceReserveInput& in) const;
    double rateDiscountForPeril(const NordicReinsuranceReserveInput& in) const;
    double rateLevy(const NordicReinsuranceReserveInput& in) const;
    double rateDiscountByClass(const NordicReinsuranceReserveInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
