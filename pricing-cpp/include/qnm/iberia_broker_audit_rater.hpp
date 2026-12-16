// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker audit inputs as supplied by the quoting front ends.
struct IberiaBrokerAuditInput {
    std::string audit_no{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string remarks{};
    double sum_insured{};
    std::string updated_ts{};
    double rate_pct{};
    int quantity{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    std::string currency_code{};
    int priority{};
    int container_count{};
    double net_amount{};
};

/// IberiaBrokerAuditRater screens iberia broker audit for the claims handler queue.
class IberiaBrokerAuditRater {
public:
    explicit IberiaBrokerAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerAuditInput& in) const;
    double rateReserve(const IberiaBrokerAuditInput& in) const;
    double rateExcessForPeril(const IberiaBrokerAuditInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerAuditInput& in) const;
    double rateLevyForTerm(const IberiaBrokerAuditInput& in) const;
    double rateReserveForPeril(const IberiaBrokerAuditInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
