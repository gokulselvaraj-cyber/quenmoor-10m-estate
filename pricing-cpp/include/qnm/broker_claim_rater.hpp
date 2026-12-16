// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker claim inputs as supplied by the quoting front ends.
struct BrokerClaimInput {
    std::string claim_no{};
    std::string broker_ref{};
    std::string status_code{};
    double sum_insured{};
    double gross_amount{};
    std::string voyage_ref{};
    int priority{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string peril_code{};
    std::string created_by{};
    double deductible_amount{};
    std::string currency_code{};
    int quantity{};
};

/// BrokerClaimRater enriches broker claim when the vessel changes flag.
class BrokerClaimRater {
public:
    explicit BrokerClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerClaimInput& in) const;
    double rateLoadingByRoute(const BrokerClaimInput& in) const;
    double rateLevyForPeril(const BrokerClaimInput& in) const;
    double rateCommission(const BrokerClaimInput& in) const;
    double rateCommissionForPeril(const BrokerClaimInput& in) const;
    double rateCommissionByRoute(const BrokerClaimInput& in) const;
    std::vector<std::string> validate(const BrokerClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
