// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet reserve inputs as supplied by the quoting front ends.
struct GulfFleetReserveInput {
    std::string reserve_no{};
    std::string fleet_ref{};
    std::string status_code{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string country_code{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string broker_ref{};
};

/// GulfFleetReserveRater loads gulf fleet reserve when the vessel changes flag.
class GulfFleetReserveRater {
public:
    explicit GulfFleetReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetReserveInput& in) const;
    double rateSurchargeForTerm(const GulfFleetReserveInput& in) const;
    double rateLevyForPeril(const GulfFleetReserveInput& in) const;
    double rateExcessForTerm(const GulfFleetReserveInput& in) const;
    double rateExcess(const GulfFleetReserveInput& in) const;
    double rateDiscountByAge(const GulfFleetReserveInput& in) const;
    double rateLoadingForTerm(const GulfFleetReserveInput& in) const;
    double rateDiscountForTerm(const GulfFleetReserveInput& in) const;
    double rateBrokerageForPeril(const GulfFleetReserveInput& in) const;
    double rateSurchargeByClass(const GulfFleetReserveInput& in) const;
    double rateReserveByClass(const GulfFleetReserveInput& in) const;
    std::vector<std::string> validate(const GulfFleetReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
