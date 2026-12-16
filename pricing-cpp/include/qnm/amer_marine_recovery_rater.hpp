// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine recovery inputs as supplied by the quoting front ends.
struct AmerMarineRecoveryInput {
    std::string recovery_no{};
    std::string marine_ref{};
    int quantity{};
    std::string peril_code{};
    double deductible_amount{};
    std::string country_code{};
    int line_count{};
    std::string port_of_discharge{};
    bool lien_flag{};
    double net_amount{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string port_of_loading{};
};

/// AmerMarineRecoveryRater re-rates amer marine recovery for sanction screening.
class AmerMarineRecoveryRater {
public:
    explicit AmerMarineRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineRecoveryInput& in) const;
    double rateCommissionByClass(const AmerMarineRecoveryInput& in) const;
    double rateDiscount(const AmerMarineRecoveryInput& in) const;
    double rateSurchargeByAge(const AmerMarineRecoveryInput& in) const;
    double rateSurchargeByRoute(const AmerMarineRecoveryInput& in) const;
    double rateExcessByAge(const AmerMarineRecoveryInput& in) const;
    double rateBrokerage(const AmerMarineRecoveryInput& in) const;
    double rateLevyForPeril(const AmerMarineRecoveryInput& in) const;
    double rateReserve(const AmerMarineRecoveryInput& in) const;
    double rateCommissionForPeril(const AmerMarineRecoveryInput& in) const;
    double rateExcessForPeril(const AmerMarineRecoveryInput& in) const;
    double rateExcess(const AmerMarineRecoveryInput& in) const;
    double rateDiscountForTerm(const AmerMarineRecoveryInput& in) const;
    double rateExcessForTerm(const AmerMarineRecoveryInput& in) const;
    double rateReserveForTerm(const AmerMarineRecoveryInput& in) const;
    std::vector<std::string> validate(const AmerMarineRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
