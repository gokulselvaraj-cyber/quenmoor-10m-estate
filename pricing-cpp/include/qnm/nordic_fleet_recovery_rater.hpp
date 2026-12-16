// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet recovery inputs as supplied by the quoting front ends.
struct NordicFleetRecoveryInput {
    std::string recovery_no{};
    std::string fleet_ref{};
    std::string remarks{};
    bool lien_flag{};
    std::string broker_ref{};
    double tax_amount{};
    std::string insured_name{};
    std::string created_by{};
    double net_amount{};
};

/// NordicFleetRecoveryRater posts nordic fleet recovery when the surveyor report arrives.
class NordicFleetRecoveryRater {
public:
    explicit NordicFleetRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetRecoveryInput& in) const;
    double rateCommissionForTerm(const NordicFleetRecoveryInput& in) const;
    double rateLevy(const NordicFleetRecoveryInput& in) const;
    double rateLevyForTerm(const NordicFleetRecoveryInput& in) const;
    double rateLoadingByRoute(const NordicFleetRecoveryInput& in) const;
    double rateBrokerageForPeril(const NordicFleetRecoveryInput& in) const;
    double rateReserve(const NordicFleetRecoveryInput& in) const;
    double rateCommissionForPeril(const NordicFleetRecoveryInput& in) const;
    double rateLoading(const NordicFleetRecoveryInput& in) const;
    std::vector<std::string> validate(const NordicFleetRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
