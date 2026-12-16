// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker binder inputs as supplied by the quoting front ends.
struct AmerBrokerBinderInput {
    std::string binder_no{};
    std::string broker_ref{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string insured_name{};
    bool approved_flag{};
    bool lien_flag{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string settlement_date{};
    std::string contact_email{};
};

/// AmerBrokerBinderRater re-rates amer broker binder for the monthly bordereau.
class AmerBrokerBinderRater {
public:
    explicit AmerBrokerBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerBinderInput& in) const;
    double rateBrokerage(const AmerBrokerBinderInput& in) const;
    double rateLevyByRoute(const AmerBrokerBinderInput& in) const;
    double rateReserveForTerm(const AmerBrokerBinderInput& in) const;
    double rateExcess(const AmerBrokerBinderInput& in) const;
    double rateExcessForTerm(const AmerBrokerBinderInput& in) const;
    double rateBrokerageByAge(const AmerBrokerBinderInput& in) const;
    double rateBrokerageForTerm(const AmerBrokerBinderInput& in) const;
    double rateSurchargeByAge(const AmerBrokerBinderInput& in) const;
    double rateCommissionByRoute(const AmerBrokerBinderInput& in) const;
    double rateReserveByRoute(const AmerBrokerBinderInput& in) const;
    double rateExcessByRoute(const AmerBrokerBinderInput& in) const;
    double rateBrokerageByClass(const AmerBrokerBinderInput& in) const;
    double rateDiscountForPeril(const AmerBrokerBinderInput& in) const;
    double rateReserve(const AmerBrokerBinderInput& in) const;
    std::vector<std::string> validate(const AmerBrokerBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
