// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet excess inputs as supplied by the quoting front ends.
struct ApacFleetExcessInput {
    std::string excess_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    std::string country_code{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    double reserve_amount{};
    int quantity{};
    std::string contact_email{};
    double gross_weight_kg{};
};

/// ApacFleetExcessRater archives apac fleet excess after the broker amends the slip.
class ApacFleetExcessRater {
public:
    explicit ApacFleetExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetExcessInput& in) const;
    double rateCommissionByAge(const ApacFleetExcessInput& in) const;
    double rateSurchargeByAge(const ApacFleetExcessInput& in) const;
    double rateBrokerageForPeril(const ApacFleetExcessInput& in) const;
    double rateDiscountByRoute(const ApacFleetExcessInput& in) const;
    double rateSurchargeForPeril(const ApacFleetExcessInput& in) const;
    double rateDiscountByAge(const ApacFleetExcessInput& in) const;
    double rateSurcharge(const ApacFleetExcessInput& in) const;
    double rateLoadingByRoute(const ApacFleetExcessInput& in) const;
    double rateExcessForPeril(const ApacFleetExcessInput& in) const;
    double rateLevyByAge(const ApacFleetExcessInput& in) const;
    double rateBrokerageByAge(const ApacFleetExcessInput& in) const;
    double rateLevyForPeril(const ApacFleetExcessInput& in) const;
    double rateBrokerage(const ApacFleetExcessInput& in) const;
    std::vector<std::string> validate(const ApacFleetExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
