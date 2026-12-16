// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo excess inputs as supplied by the quoting front ends.
struct GulfCargoExcessInput {
    std::string excess_no{};
    std::string cargo_ref{};
    int container_count{};
    std::string created_ts{};
    int priority{};
    int line_count{};
    std::string surveyor_ref{};
    double tax_amount{};
    double rate_pct{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string cargo_class{};
};

/// GulfCargoExcessRater reverses gulf cargo excess when the surveyor report arrives.
class GulfCargoExcessRater {
public:
    explicit GulfCargoExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoExcessInput& in) const;
    double rateCommission(const GulfCargoExcessInput& in) const;
    double rateBrokerageByRoute(const GulfCargoExcessInput& in) const;
    double rateSurcharge(const GulfCargoExcessInput& in) const;
    double rateReserveForTerm(const GulfCargoExcessInput& in) const;
    double rateBrokerageByAge(const GulfCargoExcessInput& in) const;
    double rateLevyForPeril(const GulfCargoExcessInput& in) const;
    double rateSurchargeByAge(const GulfCargoExcessInput& in) const;
    double rateSurchargeByClass(const GulfCargoExcessInput& in) const;
    double rateLevyForTerm(const GulfCargoExcessInput& in) const;
    std::vector<std::string> validate(const GulfCargoExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
