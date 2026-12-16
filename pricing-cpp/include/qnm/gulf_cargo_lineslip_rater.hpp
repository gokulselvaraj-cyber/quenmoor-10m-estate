// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo lineslip inputs as supplied by the quoting front ends.
struct GulfCargoLineslipInput {
    std::string lineslip_no{};
    std::string cargo_ref{};
    std::string status_code{};
    std::string settlement_date{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string updated_ts{};
};

/// GulfCargoLineslipRater reports on gulf cargo lineslip before it reaches the ledger.
class GulfCargoLineslipRater {
public:
    explicit GulfCargoLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoLineslipInput& in) const;
    double rateReserveByAge(const GulfCargoLineslipInput& in) const;
    double rateReserveByClass(const GulfCargoLineslipInput& in) const;
    double rateBrokerage(const GulfCargoLineslipInput& in) const;
    double rateCommissionByClass(const GulfCargoLineslipInput& in) const;
    double rateReserveForPeril(const GulfCargoLineslipInput& in) const;
    double rateSurchargeForTerm(const GulfCargoLineslipInput& in) const;
    double rateLoading(const GulfCargoLineslipInput& in) const;
    double rateDiscountForPeril(const GulfCargoLineslipInput& in) const;
    std::vector<std::string> validate(const GulfCargoLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
