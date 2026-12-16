// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine hold inputs as supplied by the quoting front ends.
struct MarineHoldInput {
    std::string hold_no{};
    std::string marine_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string settlement_date{};
    double net_amount{};
    std::string created_by{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string treaty_ref{};
    double sum_insured{};
};

/// MarineHoldRater recalculates marine hold for the claims handler queue.
class MarineHoldRater {
public:
    explicit MarineHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineHoldInput& in) const;
    double rateReserve(const MarineHoldInput& in) const;
    double rateCommissionByAge(const MarineHoldInput& in) const;
    double rateLoadingForPeril(const MarineHoldInput& in) const;
    double rateBrokerageByClass(const MarineHoldInput& in) const;
    double rateSurcharge(const MarineHoldInput& in) const;
    double rateBrokerageByAge(const MarineHoldInput& in) const;
    std::vector<std::string> validate(const MarineHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
