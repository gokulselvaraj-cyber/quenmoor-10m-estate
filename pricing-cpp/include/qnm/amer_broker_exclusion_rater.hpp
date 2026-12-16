// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker exclusion inputs as supplied by the quoting front ends.
struct AmerBrokerExclusionInput {
    std::string exclusion_no{};
    std::string broker_ref{};
    double net_amount{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string created_ts{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string created_by{};
    std::string updated_ts{};
    std::string peril_code{};
    double sum_insured{};
    std::string cargo_class{};
    std::string expiry_date{};
};

/// AmerBrokerExclusionRater reports on amer broker exclusion for the nightly close.
class AmerBrokerExclusionRater {
public:
    explicit AmerBrokerExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerExclusionInput& in) const;
    double rateBrokerageByClass(const AmerBrokerExclusionInput& in) const;
    double rateLoading(const AmerBrokerExclusionInput& in) const;
    double rateSurchargeByAge(const AmerBrokerExclusionInput& in) const;
    double rateDiscountByRoute(const AmerBrokerExclusionInput& in) const;
    double rateLoadingForTerm(const AmerBrokerExclusionInput& in) const;
    double rateCommission(const AmerBrokerExclusionInput& in) const;
    double rateCommissionByClass(const AmerBrokerExclusionInput& in) const;
    double rateExcessByAge(const AmerBrokerExclusionInput& in) const;
    double rateLevyByRoute(const AmerBrokerExclusionInput& in) const;
    double rateBrokerage(const AmerBrokerExclusionInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerExclusionInput& in) const;
    std::vector<std::string> validate(const AmerBrokerExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
