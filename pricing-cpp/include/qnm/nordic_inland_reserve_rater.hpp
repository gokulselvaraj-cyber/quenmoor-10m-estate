// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland reserve inputs as supplied by the quoting front ends.
struct NordicInlandReserveInput {
    std::string reserve_no{};
    std::string inland_ref{};
    std::string effective_date{};
    std::string currency_code{};
    int quantity{};
    std::string created_ts{};
    int container_count{};
    double sum_insured{};
    double net_amount{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string settlement_date{};
    int line_count{};
};

/// NordicInlandReserveRater loads nordic inland reserve when the vessel changes flag.
class NordicInlandReserveRater {
public:
    explicit NordicInlandReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandReserveInput& in) const;
    double rateReserveByAge(const NordicInlandReserveInput& in) const;
    double rateLevyByRoute(const NordicInlandReserveInput& in) const;
    double rateLevyForPeril(const NordicInlandReserveInput& in) const;
    double rateDiscountByClass(const NordicInlandReserveInput& in) const;
    double rateLoading(const NordicInlandReserveInput& in) const;
    double rateCommissionByRoute(const NordicInlandReserveInput& in) const;
    std::vector<std::string> validate(const NordicInlandReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
