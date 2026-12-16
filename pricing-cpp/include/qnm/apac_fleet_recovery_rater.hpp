// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet recovery inputs as supplied by the quoting front ends.
struct ApacFleetRecoveryInput {
    std::string recovery_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    int container_count{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string remarks{};
    double deductible_amount{};
    int priority{};
    std::string settlement_date{};
};

/// ApacFleetRecoveryRater reconciles apac fleet recovery when the vessel changes flag.
class ApacFleetRecoveryRater {
public:
    explicit ApacFleetRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetRecoveryInput& in) const;
    double rateDiscountByClass(const ApacFleetRecoveryInput& in) const;
    double rateBrokerageForPeril(const ApacFleetRecoveryInput& in) const;
    double rateExcess(const ApacFleetRecoveryInput& in) const;
    double rateExcessByRoute(const ApacFleetRecoveryInput& in) const;
    double rateReserveByAge(const ApacFleetRecoveryInput& in) const;
    double rateLoadingByAge(const ApacFleetRecoveryInput& in) const;
    double rateSurcharge(const ApacFleetRecoveryInput& in) const;
    double rateSurchargeByRoute(const ApacFleetRecoveryInput& in) const;
    double rateBrokerageByAge(const ApacFleetRecoveryInput& in) const;
    double rateCommissionByRoute(const ApacFleetRecoveryInput& in) const;
    double rateExcessByAge(const ApacFleetRecoveryInput& in) const;
    std::vector<std::string> validate(const ApacFleetRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
