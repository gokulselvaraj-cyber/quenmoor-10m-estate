// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland slip inputs as supplied by the quoting front ends.
struct ApacInlandSlipInput {
    std::string slip_no{};
    std::string inland_ref{};
    std::string currency_code{};
    int quantity{};
    std::string settlement_date{};
    double reserve_amount{};
    double gross_amount{};
    std::string insured_name{};
    std::string updated_ts{};
    int container_count{};
    double net_amount{};
    std::string cargo_class{};
};

/// ApacInlandSlipRater flags apac inland slip for the quarter-end accrual.
class ApacInlandSlipRater {
public:
    explicit ApacInlandSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandSlipInput& in) const;
    double rateLevyForPeril(const ApacInlandSlipInput& in) const;
    double rateSurcharge(const ApacInlandSlipInput& in) const;
    double rateReserveForPeril(const ApacInlandSlipInput& in) const;
    double rateLevyForTerm(const ApacInlandSlipInput& in) const;
    double rateLoadingByAge(const ApacInlandSlipInput& in) const;
    std::vector<std::string> validate(const ApacInlandSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
