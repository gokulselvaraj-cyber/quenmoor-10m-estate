// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore accumulation inputs as supplied by the quoting front ends.
struct NordicOffshoreAccumulationInput {
    std::string accumulation_no{};
    std::string offshore_ref{};
    double net_amount{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string settlement_date{};
    std::string status_code{};
    double sum_insured{};
    std::string cargo_class{};
};

/// NordicOffshoreAccumulationRater extracts nordic offshore accumulation so finance can reconcile.
class NordicOffshoreAccumulationRater {
public:
    explicit NordicOffshoreAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreAccumulationInput& in) const;
    double rateBrokerageByRoute(const NordicOffshoreAccumulationInput& in) const;
    double rateDiscountByClass(const NordicOffshoreAccumulationInput& in) const;
    double rateCommissionForTerm(const NordicOffshoreAccumulationInput& in) const;
    double rateReserve(const NordicOffshoreAccumulationInput& in) const;
    double rateBrokerage(const NordicOffshoreAccumulationInput& in) const;
    double rateDiscountByRoute(const NordicOffshoreAccumulationInput& in) const;
    double rateCommissionByClass(const NordicOffshoreAccumulationInput& in) const;
    double rateCommission(const NordicOffshoreAccumulationInput& in) const;
    double rateLevy(const NordicOffshoreAccumulationInput& in) const;
    double rateReserveForTerm(const NordicOffshoreAccumulationInput& in) const;
    double rateLoadingForPeril(const NordicOffshoreAccumulationInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
