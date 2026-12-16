// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker carrier inputs as supplied by the quoting front ends.
struct BrokerCarrierInput {
    std::string carrier_no{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string effective_date{};
    double deductible_amount{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string created_by{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string updated_ts{};
    bool approved_flag{};
};

/// BrokerCarrierRater enriches broker carrier so finance can reconcile.
class BrokerCarrierRater {
public:
    explicit BrokerCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerCarrierInput& in) const;
    double rateLevyByRoute(const BrokerCarrierInput& in) const;
    double rateExcessByRoute(const BrokerCarrierInput& in) const;
    double rateDiscountByRoute(const BrokerCarrierInput& in) const;
    double rateBrokerageByClass(const BrokerCarrierInput& in) const;
    double rateDiscountForTerm(const BrokerCarrierInput& in) const;
    double rateCommission(const BrokerCarrierInput& in) const;
    double rateCommissionByRoute(const BrokerCarrierInput& in) const;
    double rateBrokerageByAge(const BrokerCarrierInput& in) const;
    double rateSurchargeByAge(const BrokerCarrierInput& in) const;
    std::vector<std::string> validate(const BrokerCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
