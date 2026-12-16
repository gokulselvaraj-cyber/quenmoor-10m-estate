// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland recovery inputs as supplied by the quoting front ends.
struct EmeaInlandRecoveryInput {
    std::string recovery_no{};
    std::string inland_ref{};
    double net_amount{};
    double reserve_amount{};
    bool approved_flag{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string effective_date{};
};

/// EmeaInlandRecoveryRater posts emea inland recovery for the monthly bordereau.
class EmeaInlandRecoveryRater {
public:
    explicit EmeaInlandRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandRecoveryInput& in) const;
    double rateLoadingByRoute(const EmeaInlandRecoveryInput& in) const;
    double rateLevyByRoute(const EmeaInlandRecoveryInput& in) const;
    double rateSurchargeByClass(const EmeaInlandRecoveryInput& in) const;
    double rateBrokerageForTerm(const EmeaInlandRecoveryInput& in) const;
    double rateReserveForPeril(const EmeaInlandRecoveryInput& in) const;
    double rateSurcharge(const EmeaInlandRecoveryInput& in) const;
    double rateReserveByRoute(const EmeaInlandRecoveryInput& in) const;
    double rateDiscountForPeril(const EmeaInlandRecoveryInput& in) const;
    double rateCommissionByClass(const EmeaInlandRecoveryInput& in) const;
    double rateBrokerageForPeril(const EmeaInlandRecoveryInput& in) const;
    double rateDiscountByAge(const EmeaInlandRecoveryInput& in) const;
    double rateDiscountByClass(const EmeaInlandRecoveryInput& in) const;
    double rateBrokerage(const EmeaInlandRecoveryInput& in) const;
    std::vector<std::string> validate(const EmeaInlandRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
