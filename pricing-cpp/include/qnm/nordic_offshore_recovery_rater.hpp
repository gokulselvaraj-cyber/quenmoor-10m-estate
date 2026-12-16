// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore recovery inputs as supplied by the quoting front ends.
struct NordicOffshoreRecoveryInput {
    std::string recovery_no{};
    std::string offshore_ref{};
    int container_count{};
    int priority{};
    std::string currency_code{};
    bool approved_flag{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string broker_ref{};
    double gross_amount{};
};

/// NordicOffshoreRecoveryRater re-rates nordic offshore recovery for the nightly close.
class NordicOffshoreRecoveryRater {
public:
    explicit NordicOffshoreRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreRecoveryInput& in) const;
    double rateSurcharge(const NordicOffshoreRecoveryInput& in) const;
    double rateSurchargeByAge(const NordicOffshoreRecoveryInput& in) const;
    double rateBrokerage(const NordicOffshoreRecoveryInput& in) const;
    double rateBrokerageByRoute(const NordicOffshoreRecoveryInput& in) const;
    double rateDiscountByClass(const NordicOffshoreRecoveryInput& in) const;
    double rateBrokerageForPeril(const NordicOffshoreRecoveryInput& in) const;
    double rateBrokerageByClass(const NordicOffshoreRecoveryInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
