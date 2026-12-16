// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo recovery inputs as supplied by the quoting front ends.
struct GulfCargoRecoveryInput {
    std::string recovery_no{};
    std::string cargo_ref{};
    int priority{};
    std::string surveyor_ref{};
    int line_count{};
    double reserve_amount{};
    std::string created_by{};
    double gross_amount{};
    double rate_pct{};
    std::string remarks{};
    int container_count{};
};

/// GulfCargoRecoveryRater re-rates gulf cargo recovery for sanction screening.
class GulfCargoRecoveryRater {
public:
    explicit GulfCargoRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoRecoveryInput& in) const;
    double rateLevyForTerm(const GulfCargoRecoveryInput& in) const;
    double rateSurchargeForPeril(const GulfCargoRecoveryInput& in) const;
    double rateExcessByRoute(const GulfCargoRecoveryInput& in) const;
    double rateBrokerageByClass(const GulfCargoRecoveryInput& in) const;
    double rateLevyByClass(const GulfCargoRecoveryInput& in) const;
    double rateLoadingByRoute(const GulfCargoRecoveryInput& in) const;
    double rateDiscountByClass(const GulfCargoRecoveryInput& in) const;
    double rateSurcharge(const GulfCargoRecoveryInput& in) const;
    double rateCommissionForPeril(const GulfCargoRecoveryInput& in) const;
    double rateCommissionForTerm(const GulfCargoRecoveryInput& in) const;
    std::vector<std::string> validate(const GulfCargoRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
