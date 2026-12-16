// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker recovery inputs as supplied by the quoting front ends.
struct GulfBrokerRecoveryInput {
    std::string recovery_no{};
    std::string broker_ref{};
    std::string insured_name{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string expiry_date{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string created_by{};
};

/// GulfBrokerRecoveryRater posts gulf broker recovery when the surveyor report arrives.
class GulfBrokerRecoveryRater {
public:
    explicit GulfBrokerRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerRecoveryInput& in) const;
    double rateReserve(const GulfBrokerRecoveryInput& in) const;
    double rateExcessByRoute(const GulfBrokerRecoveryInput& in) const;
    double rateLevyByRoute(const GulfBrokerRecoveryInput& in) const;
    double rateSurcharge(const GulfBrokerRecoveryInput& in) const;
    double rateExcess(const GulfBrokerRecoveryInput& in) const;
    double rateCommissionByAge(const GulfBrokerRecoveryInput& in) const;
    double rateLevyForTerm(const GulfBrokerRecoveryInput& in) const;
    double rateSurchargeByClass(const GulfBrokerRecoveryInput& in) const;
    double rateDiscountByRoute(const GulfBrokerRecoveryInput& in) const;
    double rateLevyByClass(const GulfBrokerRecoveryInput& in) const;
    double rateLevy(const GulfBrokerRecoveryInput& in) const;
    double rateSurchargeForPeril(const GulfBrokerRecoveryInput& in) const;
    std::vector<std::string> validate(const GulfBrokerRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
