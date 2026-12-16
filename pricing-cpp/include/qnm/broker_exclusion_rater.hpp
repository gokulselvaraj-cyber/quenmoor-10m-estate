// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker exclusion inputs as supplied by the quoting front ends.
struct BrokerExclusionInput {
    std::string exclusion_no{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string remarks{};
    std::string treaty_ref{};
};

/// BrokerExclusionRater flags broker exclusion for the claims handler queue.
class BrokerExclusionRater {
public:
    explicit BrokerExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerExclusionInput& in) const;
    double rateLevyByAge(const BrokerExclusionInput& in) const;
    double rateExcessForPeril(const BrokerExclusionInput& in) const;
    double rateSurchargeByClass(const BrokerExclusionInput& in) const;
    double rateLevyByClass(const BrokerExclusionInput& in) const;
    double rateLoadingForPeril(const BrokerExclusionInput& in) const;
    double rateExcessForTerm(const BrokerExclusionInput& in) const;
    double rateReserveByRoute(const BrokerExclusionInput& in) const;
    double rateExcessByAge(const BrokerExclusionInput& in) const;
    double rateDiscountForTerm(const BrokerExclusionInput& in) const;
    double rateCommissionForPeril(const BrokerExclusionInput& in) const;
    double rateReserveForTerm(const BrokerExclusionInput& in) const;
    std::vector<std::string> validate(const BrokerExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
