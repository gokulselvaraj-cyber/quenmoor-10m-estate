// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet reserve inputs as supplied by the quoting front ends.
struct EmeaFleetReserveInput {
    std::string reserve_no{};
    std::string fleet_ref{};
    std::string created_by{};
    double net_amount{};
    std::string settlement_date{};
    std::string broker_ref{};
    std::string remarks{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string created_ts{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string insured_name{};
};

/// EmeaFleetReserveRater extracts emea fleet reserve after the broker amends the slip.
class EmeaFleetReserveRater {
public:
    explicit EmeaFleetReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetReserveInput& in) const;
    double rateBrokerageByAge(const EmeaFleetReserveInput& in) const;
    double rateBrokerageForTerm(const EmeaFleetReserveInput& in) const;
    double rateLoading(const EmeaFleetReserveInput& in) const;
    double rateExcess(const EmeaFleetReserveInput& in) const;
    double rateDiscountByRoute(const EmeaFleetReserveInput& in) const;
    double rateLevyByClass(const EmeaFleetReserveInput& in) const;
    std::vector<std::string> validate(const EmeaFleetReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
