// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project recovery inputs as supplied by the quoting front ends.
struct NordicProjectRecoveryInput {
    std::string recovery_no{};
    std::string project_ref{};
    double tax_amount{};
    int priority{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string status_code{};
    std::string created_by{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string peril_code{};
};

/// NordicProjectRecoveryRater approves nordic project recovery when the vessel changes flag.
class NordicProjectRecoveryRater {
public:
    explicit NordicProjectRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectRecoveryInput& in) const;
    double rateLevyByAge(const NordicProjectRecoveryInput& in) const;
    double rateBrokerageByRoute(const NordicProjectRecoveryInput& in) const;
    double rateCommissionByAge(const NordicProjectRecoveryInput& in) const;
    double rateBrokerageForPeril(const NordicProjectRecoveryInput& in) const;
    double rateExcessByRoute(const NordicProjectRecoveryInput& in) const;
    double rateLevy(const NordicProjectRecoveryInput& in) const;
    double rateDiscountByClass(const NordicProjectRecoveryInput& in) const;
    double rateExcess(const NordicProjectRecoveryInput& in) const;
    double rateExcessForTerm(const NordicProjectRecoveryInput& in) const;
    double rateDiscount(const NordicProjectRecoveryInput& in) const;
    double rateDiscountByAge(const NordicProjectRecoveryInput& in) const;
    double rateCommissionByRoute(const NordicProjectRecoveryInput& in) const;
    double rateReserve(const NordicProjectRecoveryInput& in) const;
    std::vector<std::string> validate(const NordicProjectRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
