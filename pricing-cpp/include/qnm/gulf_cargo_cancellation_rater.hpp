// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo cancellation inputs as supplied by the quoting front ends.
struct GulfCargoCancellationInput {
    std::string cancellation_no{};
    std::string cargo_ref{};
    std::string settlement_date{};
    std::string broker_ref{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string treaty_ref{};
    int priority{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    double rate_pct{};
    double deductible_amount{};
    int container_count{};
    std::string country_code{};
};

/// GulfCargoCancellationRater archives gulf cargo cancellation when the vessel changes flag.
class GulfCargoCancellationRater {
public:
    explicit GulfCargoCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoCancellationInput& in) const;
    double rateBrokerageByRoute(const GulfCargoCancellationInput& in) const;
    double rateDiscountByClass(const GulfCargoCancellationInput& in) const;
    double rateSurchargeByAge(const GulfCargoCancellationInput& in) const;
    double rateSurchargeByClass(const GulfCargoCancellationInput& in) const;
    double rateSurcharge(const GulfCargoCancellationInput& in) const;
    double rateExcess(const GulfCargoCancellationInput& in) const;
    double rateReserve(const GulfCargoCancellationInput& in) const;
    double rateExcessByRoute(const GulfCargoCancellationInput& in) const;
    double rateCommission(const GulfCargoCancellationInput& in) const;
    std::vector<std::string> validate(const GulfCargoCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
