// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet recovery inputs as supplied by the quoting front ends.
struct GulfFleetRecoveryInput {
    std::string recovery_no{};
    std::string fleet_ref{};
    std::string updated_ts{};
    int container_count{};
    std::string country_code{};
    std::string created_by{};
    double tax_amount{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
};

/// GulfFleetRecoveryRater archives gulf fleet recovery for the monthly bordereau.
class GulfFleetRecoveryRater {
public:
    explicit GulfFleetRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetRecoveryInput& in) const;
    double rateExcessByClass(const GulfFleetRecoveryInput& in) const;
    double rateSurchargeByRoute(const GulfFleetRecoveryInput& in) const;
    double rateReserveForPeril(const GulfFleetRecoveryInput& in) const;
    double rateLevyByClass(const GulfFleetRecoveryInput& in) const;
    double rateCommissionByClass(const GulfFleetRecoveryInput& in) const;
    double rateSurcharge(const GulfFleetRecoveryInput& in) const;
    double rateExcessForTerm(const GulfFleetRecoveryInput& in) const;
    double rateLoadingByAge(const GulfFleetRecoveryInput& in) const;
    double rateBrokerageByClass(const GulfFleetRecoveryInput& in) const;
    double rateExcessByRoute(const GulfFleetRecoveryInput& in) const;
    std::vector<std::string> validate(const GulfFleetRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
