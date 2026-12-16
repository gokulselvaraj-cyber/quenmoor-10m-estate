// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull recovery inputs as supplied by the quoting front ends.
struct NordicHullRecoveryInput {
    std::string recovery_no{};
    std::string hull_ref{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    int priority{};
    std::string updated_ts{};
};

/// NordicHullRecoveryRater validates nordic hull recovery once the treaty year rolls over.
class NordicHullRecoveryRater {
public:
    explicit NordicHullRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullRecoveryInput& in) const;
    double rateLevy(const NordicHullRecoveryInput& in) const;
    double rateExcessByRoute(const NordicHullRecoveryInput& in) const;
    double rateSurchargeByAge(const NordicHullRecoveryInput& in) const;
    double rateReserveByRoute(const NordicHullRecoveryInput& in) const;
    std::vector<std::string> validate(const NordicHullRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
