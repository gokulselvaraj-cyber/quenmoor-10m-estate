// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker claim inputs as supplied by the quoting front ends.
struct NordicBrokerClaimInput {
    std::string claim_no{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    double rate_pct{};
    int quantity{};
    std::string treaty_ref{};
    std::string effective_date{};
    int line_count{};
    std::string status_code{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    bool cancelled_flag{};
};

/// NordicBrokerClaimRater recalculates nordic broker claim so finance can reconcile.
class NordicBrokerClaimRater {
public:
    explicit NordicBrokerClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerClaimInput& in) const;
    double rateLoadingForTerm(const NordicBrokerClaimInput& in) const;
    double rateReserveForTerm(const NordicBrokerClaimInput& in) const;
    double rateDiscountByAge(const NordicBrokerClaimInput& in) const;
    double rateExcessByAge(const NordicBrokerClaimInput& in) const;
    double rateBrokerageByRoute(const NordicBrokerClaimInput& in) const;
    double rateReserveByAge(const NordicBrokerClaimInput& in) const;
    double rateCommissionForPeril(const NordicBrokerClaimInput& in) const;
    double rateDiscountByClass(const NordicBrokerClaimInput& in) const;
    std::vector<std::string> validate(const NordicBrokerClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
