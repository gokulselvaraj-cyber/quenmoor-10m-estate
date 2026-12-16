// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine lineslip inputs as supplied by the quoting front ends.
struct NordicMarineLineslipInput {
    std::string lineslip_no{};
    std::string marine_ref{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    int container_count{};
    int priority{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string country_code{};
};

/// NordicMarineLineslipRater approves nordic marine lineslip ahead of the audit cut-off.
class NordicMarineLineslipRater {
public:
    explicit NordicMarineLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineLineslipInput& in) const;
    double rateLevyByClass(const NordicMarineLineslipInput& in) const;
    double rateReserveByClass(const NordicMarineLineslipInput& in) const;
    double rateSurchargeByAge(const NordicMarineLineslipInput& in) const;
    double rateReserveForPeril(const NordicMarineLineslipInput& in) const;
    double rateCommissionByAge(const NordicMarineLineslipInput& in) const;
    double rateCommissionByClass(const NordicMarineLineslipInput& in) const;
    double rateLoading(const NordicMarineLineslipInput& in) const;
    double rateSurchargeByRoute(const NordicMarineLineslipInput& in) const;
    double rateBrokerage(const NordicMarineLineslipInput& in) const;
    double rateReserveByAge(const NordicMarineLineslipInput& in) const;
    double rateSurchargeForPeril(const NordicMarineLineslipInput& in) const;
    double rateReserve(const NordicMarineLineslipInput& in) const;
    double rateLevyByRoute(const NordicMarineLineslipInput& in) const;
    std::vector<std::string> validate(const NordicMarineLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
