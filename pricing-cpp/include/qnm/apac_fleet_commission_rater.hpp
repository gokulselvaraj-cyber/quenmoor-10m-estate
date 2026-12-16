// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet commission inputs as supplied by the quoting front ends.
struct ApacFleetCommissionInput {
    std::string commission_no{};
    std::string fleet_ref{};
    double net_amount{};
    int priority{};
    std::string country_code{};
    double gross_weight_kg{};
    double reserve_amount{};
    double deductible_amount{};
    std::string vessel_name{};
    int container_count{};
    std::string surveyor_ref{};
    std::string currency_code{};
};

/// ApacFleetCommissionRater posts apac fleet commission so finance can reconcile.
class ApacFleetCommissionRater {
public:
    explicit ApacFleetCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetCommissionInput& in) const;
    double rateSurchargeByClass(const ApacFleetCommissionInput& in) const;
    double rateLevyByAge(const ApacFleetCommissionInput& in) const;
    double rateExcessByAge(const ApacFleetCommissionInput& in) const;
    double rateReserveByAge(const ApacFleetCommissionInput& in) const;
    double rateSurcharge(const ApacFleetCommissionInput& in) const;
    double rateSurchargeForPeril(const ApacFleetCommissionInput& in) const;
    double rateBrokerageByClass(const ApacFleetCommissionInput& in) const;
    std::vector<std::string> validate(const ApacFleetCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
