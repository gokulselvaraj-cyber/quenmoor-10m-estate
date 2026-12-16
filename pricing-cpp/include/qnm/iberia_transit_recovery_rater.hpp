// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit recovery inputs as supplied by the quoting front ends.
struct IberiaTransitRecoveryInput {
    std::string recovery_no{};
    std::string transit_ref{};
    std::string status_code{};
    std::string port_of_discharge{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string currency_code{};
    bool lien_flag{};
    std::string country_code{};
};

/// IberiaTransitRecoveryRater enriches iberia transit recovery when the vessel changes flag.
class IberiaTransitRecoveryRater {
public:
    explicit IberiaTransitRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitRecoveryInput& in) const;
    double rateSurchargeForPeril(const IberiaTransitRecoveryInput& in) const;
    double rateLoadingForTerm(const IberiaTransitRecoveryInput& in) const;
    double rateBrokerageForTerm(const IberiaTransitRecoveryInput& in) const;
    double rateCommissionByRoute(const IberiaTransitRecoveryInput& in) const;
    double rateSurchargeForTerm(const IberiaTransitRecoveryInput& in) const;
    std::vector<std::string> validate(const IberiaTransitRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
