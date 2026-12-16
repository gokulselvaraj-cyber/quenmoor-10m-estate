// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine adjuster inputs as supplied by the quoting front ends.
struct GulfMarineAdjusterInput {
    std::string adjuster_no{};
    std::string marine_ref{};
    std::string insured_name{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string updated_ts{};
    int priority{};
    double deductible_amount{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
};

/// GulfMarineAdjusterRater posts gulf marine adjuster for sanction screening.
class GulfMarineAdjusterRater {
public:
    explicit GulfMarineAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineAdjusterInput& in) const;
    double rateReserveByClass(const GulfMarineAdjusterInput& in) const;
    double rateDiscountByAge(const GulfMarineAdjusterInput& in) const;
    double rateCommissionByClass(const GulfMarineAdjusterInput& in) const;
    double rateReserveForTerm(const GulfMarineAdjusterInput& in) const;
    double rateDiscountForTerm(const GulfMarineAdjusterInput& in) const;
    double rateCommission(const GulfMarineAdjusterInput& in) const;
    double rateSurchargeByRoute(const GulfMarineAdjusterInput& in) const;
    double rateBrokerage(const GulfMarineAdjusterInput& in) const;
    double rateLevyByRoute(const GulfMarineAdjusterInput& in) const;
    double rateSurchargeForPeril(const GulfMarineAdjusterInput& in) const;
    double rateReserve(const GulfMarineAdjusterInput& in) const;
    double rateExcess(const GulfMarineAdjusterInput& in) const;
    double rateCommissionForTerm(const GulfMarineAdjusterInput& in) const;
    double rateCommissionByRoute(const GulfMarineAdjusterInput& in) const;
    std::vector<std::string> validate(const GulfMarineAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
