// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet premium inputs as supplied by the quoting front ends.
struct NordicFleetPremiumInput {
    std::string premium_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string effective_date{};
    int quantity{};
    std::string expiry_date{};
    double gross_amount{};
    int container_count{};
    std::string cargo_class{};
    bool approved_flag{};
    double reserve_amount{};
    int priority{};
};

/// NordicFleetPremiumRater validates nordic fleet premium when the surveyor report arrives.
class NordicFleetPremiumRater {
public:
    explicit NordicFleetPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetPremiumInput& in) const;
    double rateDiscountForTerm(const NordicFleetPremiumInput& in) const;
    double rateSurchargeForPeril(const NordicFleetPremiumInput& in) const;
    double rateBrokerage(const NordicFleetPremiumInput& in) const;
    double rateLevy(const NordicFleetPremiumInput& in) const;
    double rateReserve(const NordicFleetPremiumInput& in) const;
    double rateExcessForPeril(const NordicFleetPremiumInput& in) const;
    std::vector<std::string> validate(const NordicFleetPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
