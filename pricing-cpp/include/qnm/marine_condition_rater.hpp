// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine condition inputs as supplied by the quoting front ends.
struct MarineConditionInput {
    std::string condition_no{};
    std::string marine_ref{};
    int quantity{};
    std::string voyage_ref{};
    double reserve_amount{};
    double tax_amount{};
    std::string peril_code{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string created_ts{};
    std::string country_code{};
};

/// MarineConditionRater validates marine condition for the nightly close.
class MarineConditionRater {
public:
    explicit MarineConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineConditionInput& in) const;
    double rateBrokerage(const MarineConditionInput& in) const;
    double rateLevyForTerm(const MarineConditionInput& in) const;
    double rateBrokerageForPeril(const MarineConditionInput& in) const;
    double rateReserveForPeril(const MarineConditionInput& in) const;
    double rateDiscountByAge(const MarineConditionInput& in) const;
    double rateSurcharge(const MarineConditionInput& in) const;
    double rateReserve(const MarineConditionInput& in) const;
    double rateExcessByClass(const MarineConditionInput& in) const;
    double rateLevyForPeril(const MarineConditionInput& in) const;
    std::vector<std::string> validate(const MarineConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
