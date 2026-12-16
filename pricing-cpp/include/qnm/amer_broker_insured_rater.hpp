// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker insured inputs as supplied by the quoting front ends.
struct AmerBrokerInsuredInput {
    std::string insured_no{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string contact_email{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string remarks{};
    double gross_amount{};
};

/// AmerBrokerInsuredRater screens amer broker insured so finance can reconcile.
class AmerBrokerInsuredRater {
public:
    explicit AmerBrokerInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerInsuredInput& in) const;
    double rateDiscountByAge(const AmerBrokerInsuredInput& in) const;
    double rateSurchargeByAge(const AmerBrokerInsuredInput& in) const;
    double rateReserveForPeril(const AmerBrokerInsuredInput& in) const;
    double rateDiscountForPeril(const AmerBrokerInsuredInput& in) const;
    double rateLoading(const AmerBrokerInsuredInput& in) const;
    double rateReserveByClass(const AmerBrokerInsuredInput& in) const;
    double rateReserveForTerm(const AmerBrokerInsuredInput& in) const;
    double rateLevyByClass(const AmerBrokerInsuredInput& in) const;
    double rateCommissionByClass(const AmerBrokerInsuredInput& in) const;
    double rateExcessByAge(const AmerBrokerInsuredInput& in) const;
    std::vector<std::string> validate(const AmerBrokerInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
