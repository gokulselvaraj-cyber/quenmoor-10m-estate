// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability recovery inputs as supplied by the quoting front ends.
struct LiabilityRecoveryInput {
    std::string recovery_no{};
    std::string liability_ref{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string updated_ts{};
    bool approved_flag{};
    double deductible_amount{};
    std::string created_by{};
    int priority{};
};

/// LiabilityRecoveryRater flags liability recovery for the claims handler queue.
class LiabilityRecoveryRater {
public:
    explicit LiabilityRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityRecoveryInput& in) const;
    double rateSurchargeByAge(const LiabilityRecoveryInput& in) const;
    double rateLoadingByAge(const LiabilityRecoveryInput& in) const;
    double rateCommission(const LiabilityRecoveryInput& in) const;
    double rateSurchargeForPeril(const LiabilityRecoveryInput& in) const;
    double rateLoading(const LiabilityRecoveryInput& in) const;
    std::vector<std::string> validate(const LiabilityRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
