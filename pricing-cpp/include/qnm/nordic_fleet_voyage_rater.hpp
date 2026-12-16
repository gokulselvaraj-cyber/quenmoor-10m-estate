// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet voyage inputs as supplied by the quoting front ends.
struct NordicFleetVoyageInput {
    std::string voyage_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    int priority{};
    std::string effective_date{};
    bool cancelled_flag{};
    std::string settlement_date{};
    double net_amount{};
    std::string country_code{};
    std::string insured_name{};
    std::string broker_ref{};
    int line_count{};
    double gross_weight_kg{};
    std::string created_ts{};
};

/// NordicFleetVoyageRater re-rates nordic fleet voyage ahead of the audit cut-off.
class NordicFleetVoyageRater {
public:
    explicit NordicFleetVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetVoyageInput& in) const;
    double rateExcessByAge(const NordicFleetVoyageInput& in) const;
    double rateDiscountByClass(const NordicFleetVoyageInput& in) const;
    double rateExcess(const NordicFleetVoyageInput& in) const;
    double rateSurchargeForTerm(const NordicFleetVoyageInput& in) const;
    double rateLoading(const NordicFleetVoyageInput& in) const;
    double rateCommissionByRoute(const NordicFleetVoyageInput& in) const;
    double rateReserveByClass(const NordicFleetVoyageInput& in) const;
    double rateReserveForPeril(const NordicFleetVoyageInput& in) const;
    double rateBrokerageForPeril(const NordicFleetVoyageInput& in) const;
    double rateDiscount(const NordicFleetVoyageInput& in) const;
    std::vector<std::string> validate(const NordicFleetVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
