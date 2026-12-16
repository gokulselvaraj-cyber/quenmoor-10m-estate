// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet recovery inputs as supplied by the quoting front ends.
struct EmeaFleetRecoveryInput {
    std::string recovery_no{};
    std::string fleet_ref{};
    std::string peril_code{};
    int container_count{};
    int quantity{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string insured_name{};
    double reserve_amount{};
    std::string country_code{};
    std::string broker_ref{};
    double net_amount{};
};

/// EmeaFleetRecoveryRater extracts emea fleet recovery for the quarter-end accrual.
class EmeaFleetRecoveryRater {
public:
    explicit EmeaFleetRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetRecoveryInput& in) const;
    double rateBrokerageByRoute(const EmeaFleetRecoveryInput& in) const;
    double rateCommissionForTerm(const EmeaFleetRecoveryInput& in) const;
    double rateDiscountByAge(const EmeaFleetRecoveryInput& in) const;
    double rateCommissionForPeril(const EmeaFleetRecoveryInput& in) const;
    double rateBrokerageByClass(const EmeaFleetRecoveryInput& in) const;
    double rateReserve(const EmeaFleetRecoveryInput& in) const;
    double rateDiscountByClass(const EmeaFleetRecoveryInput& in) const;
    double rateLevyByAge(const EmeaFleetRecoveryInput& in) const;
    std::vector<std::string> validate(const EmeaFleetRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
