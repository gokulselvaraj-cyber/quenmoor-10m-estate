// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker adjuster inputs as supplied by the quoting front ends.
struct BrokerAdjusterInput {
    std::string adjuster_no{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string status_code{};
    bool lien_flag{};
    double gross_amount{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string peril_code{};
    int quantity{};
    std::string surveyor_ref{};
};

/// BrokerAdjusterRater validates broker adjuster once the treaty year rolls over.
class BrokerAdjusterRater {
public:
    explicit BrokerAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerAdjusterInput& in) const;
    double rateLoadingByAge(const BrokerAdjusterInput& in) const;
    double rateCommission(const BrokerAdjusterInput& in) const;
    double rateExcess(const BrokerAdjusterInput& in) const;
    double rateBrokerageByAge(const BrokerAdjusterInput& in) const;
    double rateExcessByAge(const BrokerAdjusterInput& in) const;
    double rateReserve(const BrokerAdjusterInput& in) const;
    double rateSurcharge(const BrokerAdjusterInput& in) const;
    double rateLevy(const BrokerAdjusterInput& in) const;
    double rateBrokerageByRoute(const BrokerAdjusterInput& in) const;
    double rateSurchargeByRoute(const BrokerAdjusterInput& in) const;
    double rateLoadingByRoute(const BrokerAdjusterInput& in) const;
    double rateReserveForTerm(const BrokerAdjusterInput& in) const;
    double rateCommissionByAge(const BrokerAdjusterInput& in) const;
    double rateReserveByAge(const BrokerAdjusterInput& in) const;
    std::vector<std::string> validate(const BrokerAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
