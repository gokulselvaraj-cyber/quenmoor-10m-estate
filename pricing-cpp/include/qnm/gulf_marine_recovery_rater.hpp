// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine recovery inputs as supplied by the quoting front ends.
struct GulfMarineRecoveryInput {
    std::string recovery_no{};
    std::string marine_ref{};
    int quantity{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string contact_email{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string insured_name{};
};

/// GulfMarineRecoveryRater re-rates gulf marine recovery for sanction screening.
class GulfMarineRecoveryRater {
public:
    explicit GulfMarineRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineRecoveryInput& in) const;
    double rateDiscountForTerm(const GulfMarineRecoveryInput& in) const;
    double rateReserveForTerm(const GulfMarineRecoveryInput& in) const;
    double rateExcessByClass(const GulfMarineRecoveryInput& in) const;
    double rateBrokerageByRoute(const GulfMarineRecoveryInput& in) const;
    double rateBrokerage(const GulfMarineRecoveryInput& in) const;
    double rateDiscountByRoute(const GulfMarineRecoveryInput& in) const;
    double rateCommissionForPeril(const GulfMarineRecoveryInput& in) const;
    double rateLoadingByAge(const GulfMarineRecoveryInput& in) const;
    double rateCommissionByRoute(const GulfMarineRecoveryInput& in) const;
    double rateExcessByAge(const GulfMarineRecoveryInput& in) const;
    double rateCommissionByAge(const GulfMarineRecoveryInput& in) const;
    double rateDiscountByAge(const GulfMarineRecoveryInput& in) const;
    std::vector<std::string> validate(const GulfMarineRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
