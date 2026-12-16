// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker settlement inputs as supplied by the quoting front ends.
struct NordicBrokerSettlementInput {
    std::string settlement_no{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string expiry_date{};
    std::string treaty_ref{};
    double gross_amount{};
    int priority{};
    std::string country_code{};
    std::string peril_code{};
    std::string port_of_loading{};
};

/// NordicBrokerSettlementRater extracts nordic broker settlement so finance can reconcile.
class NordicBrokerSettlementRater {
public:
    explicit NordicBrokerSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerSettlementInput& in) const;
    double rateLoadingByClass(const NordicBrokerSettlementInput& in) const;
    double rateCommission(const NordicBrokerSettlementInput& in) const;
    double rateLevyForPeril(const NordicBrokerSettlementInput& in) const;
    double rateSurchargeByAge(const NordicBrokerSettlementInput& in) const;
    double rateDiscountByAge(const NordicBrokerSettlementInput& in) const;
    std::vector<std::string> validate(const NordicBrokerSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
