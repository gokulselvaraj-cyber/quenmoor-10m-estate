// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker recovery inputs as supplied by the quoting front ends.
struct ApacBrokerRecoveryInput {
    std::string recovery_no{};
    std::string broker_ref{};
    bool approved_flag{};
    int priority{};
    std::string settlement_date{};
    double deductible_amount{};
    std::string treaty_ref{};
    double net_amount{};
    int quantity{};
};

/// ApacBrokerRecoveryRater validates apac broker recovery when the vessel changes flag.
class ApacBrokerRecoveryRater {
public:
    explicit ApacBrokerRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerRecoveryInput& in) const;
    double rateReserveByRoute(const ApacBrokerRecoveryInput& in) const;
    double rateLevy(const ApacBrokerRecoveryInput& in) const;
    double rateExcessForPeril(const ApacBrokerRecoveryInput& in) const;
    double rateDiscount(const ApacBrokerRecoveryInput& in) const;
    double rateSurcharge(const ApacBrokerRecoveryInput& in) const;
    double rateReserveByAge(const ApacBrokerRecoveryInput& in) const;
    double rateCommissionByClass(const ApacBrokerRecoveryInput& in) const;
    double rateExcessByClass(const ApacBrokerRecoveryInput& in) const;
    double rateDiscountByAge(const ApacBrokerRecoveryInput& in) const;
    double rateExcessByAge(const ApacBrokerRecoveryInput& in) const;
    double rateLevyByAge(const ApacBrokerRecoveryInput& in) const;
    std::vector<std::string> validate(const ApacBrokerRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
