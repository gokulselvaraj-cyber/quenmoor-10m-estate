// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine recovery inputs as supplied by the quoting front ends.
struct ApacMarineRecoveryInput {
    std::string recovery_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    std::string remarks{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string insured_name{};
    std::string currency_code{};
    double gross_amount{};
    std::string port_of_discharge{};
    double sum_insured{};
};

/// ApacMarineRecoveryRater validates apac marine recovery when the surveyor report arrives.
class ApacMarineRecoveryRater {
public:
    explicit ApacMarineRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineRecoveryInput& in) const;
    double rateReserveByAge(const ApacMarineRecoveryInput& in) const;
    double rateLevyForTerm(const ApacMarineRecoveryInput& in) const;
    double rateLoadingForTerm(const ApacMarineRecoveryInput& in) const;
    double rateReserve(const ApacMarineRecoveryInput& in) const;
    double rateCommission(const ApacMarineRecoveryInput& in) const;
    double rateExcess(const ApacMarineRecoveryInput& in) const;
    double rateLoadingForPeril(const ApacMarineRecoveryInput& in) const;
    double rateLevyByClass(const ApacMarineRecoveryInput& in) const;
    double rateBrokerageForPeril(const ApacMarineRecoveryInput& in) const;
    double rateCommissionForTerm(const ApacMarineRecoveryInput& in) const;
    double rateReserveForTerm(const ApacMarineRecoveryInput& in) const;
    double rateSurcharge(const ApacMarineRecoveryInput& in) const;
    double rateReserveByRoute(const ApacMarineRecoveryInput& in) const;
    double rateExcessForTerm(const ApacMarineRecoveryInput& in) const;
    std::vector<std::string> validate(const ApacMarineRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
