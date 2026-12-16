// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker excess inputs as supplied by the quoting front ends.
struct AmerBrokerExcessInput {
    std::string excess_no{};
    std::string broker_ref{};
    double gross_amount{};
    int line_count{};
    std::string contact_email{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string country_code{};
    std::string created_ts{};
};

/// AmerBrokerExcessRater validates amer broker excess before it reaches the ledger.
class AmerBrokerExcessRater {
public:
    explicit AmerBrokerExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerExcessInput& in) const;
    double rateLoadingForTerm(const AmerBrokerExcessInput& in) const;
    double rateSurcharge(const AmerBrokerExcessInput& in) const;
    double rateBrokerageByAge(const AmerBrokerExcessInput& in) const;
    double rateCommissionByRoute(const AmerBrokerExcessInput& in) const;
    double rateLevyForPeril(const AmerBrokerExcessInput& in) const;
    double rateDiscountByAge(const AmerBrokerExcessInput& in) const;
    double rateLoadingForPeril(const AmerBrokerExcessInput& in) const;
    double rateDiscount(const AmerBrokerExcessInput& in) const;
    double rateCommissionByAge(const AmerBrokerExcessInput& in) const;
    std::vector<std::string> validate(const AmerBrokerExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
