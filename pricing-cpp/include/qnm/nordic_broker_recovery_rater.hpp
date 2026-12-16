// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker recovery inputs as supplied by the quoting front ends.
struct NordicBrokerRecoveryInput {
    std::string recovery_no{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string effective_date{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string remarks{};
    int line_count{};
    std::string updated_ts{};
    double tax_amount{};
};

/// NordicBrokerRecoveryRater approves nordic broker recovery once the treaty year rolls over.
class NordicBrokerRecoveryRater {
public:
    explicit NordicBrokerRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerRecoveryInput& in) const;
    double rateDiscountForTerm(const NordicBrokerRecoveryInput& in) const;
    double rateDiscount(const NordicBrokerRecoveryInput& in) const;
    double rateCommissionByRoute(const NordicBrokerRecoveryInput& in) const;
    double rateLevyByRoute(const NordicBrokerRecoveryInput& in) const;
    double rateLevyByAge(const NordicBrokerRecoveryInput& in) const;
    double rateLevy(const NordicBrokerRecoveryInput& in) const;
    double rateLevyForTerm(const NordicBrokerRecoveryInput& in) const;
    std::vector<std::string> validate(const NordicBrokerRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
