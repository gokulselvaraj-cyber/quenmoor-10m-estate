// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit recovery inputs as supplied by the quoting front ends.
struct ApacTransitRecoveryInput {
    std::string recovery_no{};
    std::string transit_ref{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string expiry_date{};
    double net_amount{};
    std::string settlement_date{};
    int priority{};
    double sum_insured{};
};

/// ApacTransitRecoveryRater screens apac transit recovery so finance can reconcile.
class ApacTransitRecoveryRater {
public:
    explicit ApacTransitRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitRecoveryInput& in) const;
    double rateDiscountForTerm(const ApacTransitRecoveryInput& in) const;
    double rateBrokerage(const ApacTransitRecoveryInput& in) const;
    double rateLevyByClass(const ApacTransitRecoveryInput& in) const;
    double rateReserveByClass(const ApacTransitRecoveryInput& in) const;
    double rateSurchargeByAge(const ApacTransitRecoveryInput& in) const;
    std::vector<std::string> validate(const ApacTransitRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
