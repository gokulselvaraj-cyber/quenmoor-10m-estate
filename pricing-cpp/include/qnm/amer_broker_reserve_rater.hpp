// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker reserve inputs as supplied by the quoting front ends.
struct AmerBrokerReserveInput {
    std::string reserve_no{};
    std::string broker_ref{};
    std::string remarks{};
    std::string settlement_date{};
    std::string port_of_loading{};
    std::string currency_code{};
    double sum_insured{};
    std::string expiry_date{};
    int priority{};
    double gross_amount{};
    bool lien_flag{};
};

/// AmerBrokerReserveRater allocates amer broker reserve for sanction screening.
class AmerBrokerReserveRater {
public:
    explicit AmerBrokerReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerReserveInput& in) const;
    double rateDiscountForPeril(const AmerBrokerReserveInput& in) const;
    double rateLevyByRoute(const AmerBrokerReserveInput& in) const;
    double rateExcessForTerm(const AmerBrokerReserveInput& in) const;
    double rateCommissionForTerm(const AmerBrokerReserveInput& in) const;
    double rateReserve(const AmerBrokerReserveInput& in) const;
    double rateReserveForTerm(const AmerBrokerReserveInput& in) const;
    double rateBrokerageForPeril(const AmerBrokerReserveInput& in) const;
    double rateSurchargeByAge(const AmerBrokerReserveInput& in) const;
    double rateSurchargeByClass(const AmerBrokerReserveInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerReserveInput& in) const;
    double rateBrokerageByRoute(const AmerBrokerReserveInput& in) const;
    double rateExcess(const AmerBrokerReserveInput& in) const;
    double rateBrokerageForTerm(const AmerBrokerReserveInput& in) const;
    double rateLoadingForTerm(const AmerBrokerReserveInput& in) const;
    std::vector<std::string> validate(const AmerBrokerReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
