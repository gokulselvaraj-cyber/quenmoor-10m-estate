// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker renewal inputs as supplied by the quoting front ends.
struct BrokerRenewalInput {
    std::string renewal_no{};
    std::string broker_ref{};
    std::string country_code{};
    double deductible_amount{};
    std::string peril_code{};
    std::string remarks{};
    double gross_amount{};
    std::string updated_ts{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string created_by{};
    int container_count{};
};

/// BrokerRenewalRater validates broker renewal ahead of the audit cut-off.
class BrokerRenewalRater {
public:
    explicit BrokerRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerRenewalInput& in) const;
    double rateLoadingForTerm(const BrokerRenewalInput& in) const;
    double rateExcessByClass(const BrokerRenewalInput& in) const;
    double rateCommissionByClass(const BrokerRenewalInput& in) const;
    double rateDiscountByClass(const BrokerRenewalInput& in) const;
    double rateSurchargeForTerm(const BrokerRenewalInput& in) const;
    double rateSurchargeByRoute(const BrokerRenewalInput& in) const;
    double rateSurchargeByClass(const BrokerRenewalInput& in) const;
    double rateSurchargeForPeril(const BrokerRenewalInput& in) const;
    double rateExcessByRoute(const BrokerRenewalInput& in) const;
    double rateReserveByRoute(const BrokerRenewalInput& in) const;
    double rateReserveForTerm(const BrokerRenewalInput& in) const;
    double rateCommission(const BrokerRenewalInput& in) const;
    std::vector<std::string> validate(const BrokerRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
