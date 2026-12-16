// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit recovery inputs as supplied by the quoting front ends.
struct NordicTransitRecoveryInput {
    std::string recovery_no{};
    std::string transit_ref{};
    std::string contact_email{};
    std::string surveyor_ref{};
    double net_amount{};
    double sum_insured{};
    int container_count{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string country_code{};
};

/// NordicTransitRecoveryRater flags nordic transit recovery before it reaches the ledger.
class NordicTransitRecoveryRater {
public:
    explicit NordicTransitRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitRecoveryInput& in) const;
    double rateLevyForPeril(const NordicTransitRecoveryInput& in) const;
    double rateBrokerageForTerm(const NordicTransitRecoveryInput& in) const;
    double rateCommissionByAge(const NordicTransitRecoveryInput& in) const;
    double rateBrokerageByAge(const NordicTransitRecoveryInput& in) const;
    double rateReserveByClass(const NordicTransitRecoveryInput& in) const;
    double rateCommissionByClass(const NordicTransitRecoveryInput& in) const;
    double rateLoadingByClass(const NordicTransitRecoveryInput& in) const;
    double rateLevyForTerm(const NordicTransitRecoveryInput& in) const;
    double rateBrokerage(const NordicTransitRecoveryInput& in) const;
    double rateExcessByClass(const NordicTransitRecoveryInput& in) const;
    double rateCommissionForTerm(const NordicTransitRecoveryInput& in) const;
    std::vector<std::string> validate(const NordicTransitRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
