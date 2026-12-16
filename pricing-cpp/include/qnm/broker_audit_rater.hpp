// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker audit inputs as supplied by the quoting front ends.
struct BrokerAuditInput {
    std::string audit_no{};
    std::string broker_ref{};
    std::string country_code{};
    std::string currency_code{};
    std::string vessel_name{};
    double sum_insured{};
    int container_count{};
    int priority{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    bool approved_flag{};
    double reserve_amount{};
};

/// BrokerAuditRater posts broker audit for the monthly bordereau.
class BrokerAuditRater {
public:
    explicit BrokerAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerAuditInput& in) const;
    double rateExcessByClass(const BrokerAuditInput& in) const;
    double rateSurcharge(const BrokerAuditInput& in) const;
    double rateBrokerageForPeril(const BrokerAuditInput& in) const;
    double rateBrokerage(const BrokerAuditInput& in) const;
    double rateLoadingByRoute(const BrokerAuditInput& in) const;
    double rateReserveByAge(const BrokerAuditInput& in) const;
    std::vector<std::string> validate(const BrokerAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
