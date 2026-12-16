// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore recovery inputs as supplied by the quoting front ends.
struct EmeaOffshoreRecoveryInput {
    std::string recovery_no{};
    std::string offshore_ref{};
    int quantity{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string insured_name{};
    int container_count{};
    double tax_amount{};
    std::string treaty_ref{};
};

/// EmeaOffshoreRecoveryRater approves emea offshore recovery for the monthly bordereau.
class EmeaOffshoreRecoveryRater {
public:
    explicit EmeaOffshoreRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreRecoveryInput& in) const;
    double rateCommissionForTerm(const EmeaOffshoreRecoveryInput& in) const;
    double rateSurcharge(const EmeaOffshoreRecoveryInput& in) const;
    double rateBrokerageByAge(const EmeaOffshoreRecoveryInput& in) const;
    double rateDiscount(const EmeaOffshoreRecoveryInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreRecoveryInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreRecoveryInput& in) const;
    double rateSurchargeByClass(const EmeaOffshoreRecoveryInput& in) const;
    double rateLevy(const EmeaOffshoreRecoveryInput& in) const;
    double rateLevyForTerm(const EmeaOffshoreRecoveryInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
