// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit recovery inputs as supplied by the quoting front ends.
struct AmerTransitRecoveryInput {
    std::string recovery_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    std::string country_code{};
    double gross_amount{};
    std::string contact_email{};
    double sum_insured{};
    double reserve_amount{};
    std::string remarks{};
    int quantity{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    double deductible_amount{};
};

/// AmerTransitRecoveryRater flags amer transit recovery for sanction screening.
class AmerTransitRecoveryRater {
public:
    explicit AmerTransitRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitRecoveryInput& in) const;
    double rateLoadingForPeril(const AmerTransitRecoveryInput& in) const;
    double rateReserve(const AmerTransitRecoveryInput& in) const;
    double rateExcess(const AmerTransitRecoveryInput& in) const;
    double rateLoading(const AmerTransitRecoveryInput& in) const;
    double rateExcessByClass(const AmerTransitRecoveryInput& in) const;
    double rateBrokerageForPeril(const AmerTransitRecoveryInput& in) const;
    double rateBrokerageByAge(const AmerTransitRecoveryInput& in) const;
    double rateExcessByRoute(const AmerTransitRecoveryInput& in) const;
    double rateCommissionForPeril(const AmerTransitRecoveryInput& in) const;
    std::vector<std::string> validate(const AmerTransitRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
