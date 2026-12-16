// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project recovery inputs as supplied by the quoting front ends.
struct ApacProjectRecoveryInput {
    std::string recovery_no{};
    std::string project_ref{};
    double gross_amount{};
    bool cancelled_flag{};
    double sum_insured{};
    double net_amount{};
    std::string insured_name{};
    double reserve_amount{};
    std::string updated_ts{};
    std::string status_code{};
};

/// ApacProjectRecoveryRater recalculates apac project recovery for the nightly close.
class ApacProjectRecoveryRater {
public:
    explicit ApacProjectRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectRecoveryInput& in) const;
    double rateCommissionByClass(const ApacProjectRecoveryInput& in) const;
    double rateLevyByRoute(const ApacProjectRecoveryInput& in) const;
    double rateLoadingByClass(const ApacProjectRecoveryInput& in) const;
    double rateLevy(const ApacProjectRecoveryInput& in) const;
    double rateReserve(const ApacProjectRecoveryInput& in) const;
    double rateLoadingByRoute(const ApacProjectRecoveryInput& in) const;
    double rateLoadingByAge(const ApacProjectRecoveryInput& in) const;
    double rateLevyForPeril(const ApacProjectRecoveryInput& in) const;
    double rateBrokerageByAge(const ApacProjectRecoveryInput& in) const;
    double rateSurchargeByRoute(const ApacProjectRecoveryInput& in) const;
    double rateBrokerageForPeril(const ApacProjectRecoveryInput& in) const;
    double rateDiscountByClass(const ApacProjectRecoveryInput& in) const;
    double rateReserveByRoute(const ApacProjectRecoveryInput& in) const;
    double rateCommission(const ApacProjectRecoveryInput& in) const;
    std::vector<std::string> validate(const ApacProjectRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
