// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo adjuster inputs as supplied by the quoting front ends.
struct ApacCargoAdjusterInput {
    std::string adjuster_no{};
    std::string cargo_ref{};
    bool approved_flag{};
    std::string created_ts{};
    std::string peril_code{};
    std::string port_of_loading{};
    double reserve_amount{};
    int priority{};
    double rate_pct{};
    double tax_amount{};
    double deductible_amount{};
    double sum_insured{};
};

/// ApacCargoAdjusterRater loads apac cargo adjuster so finance can reconcile.
class ApacCargoAdjusterRater {
public:
    explicit ApacCargoAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoAdjusterInput& in) const;
    double rateReserveByClass(const ApacCargoAdjusterInput& in) const;
    double rateCommissionByClass(const ApacCargoAdjusterInput& in) const;
    double rateCommission(const ApacCargoAdjusterInput& in) const;
    double rateExcess(const ApacCargoAdjusterInput& in) const;
    double rateDiscountByAge(const ApacCargoAdjusterInput& in) const;
    double rateLevyForPeril(const ApacCargoAdjusterInput& in) const;
    double rateExcessForPeril(const ApacCargoAdjusterInput& in) const;
    double rateDiscountForTerm(const ApacCargoAdjusterInput& in) const;
    double rateExcessByAge(const ApacCargoAdjusterInput& in) const;
    double rateSurchargeForPeril(const ApacCargoAdjusterInput& in) const;
    double rateBrokerage(const ApacCargoAdjusterInput& in) const;
    std::vector<std::string> validate(const ApacCargoAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
