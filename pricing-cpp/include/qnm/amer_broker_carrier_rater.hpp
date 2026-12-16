// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker carrier inputs as supplied by the quoting front ends.
struct AmerBrokerCarrierInput {
    std::string carrier_no{};
    std::string broker_ref{};
    std::string created_ts{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string currency_code{};
    double sum_insured{};
    double net_amount{};
    std::string vessel_name{};
    std::string status_code{};
};

/// AmerBrokerCarrierRater allocates amer broker carrier for the quarter-end accrual.
class AmerBrokerCarrierRater {
public:
    explicit AmerBrokerCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerCarrierInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerCarrierInput& in) const;
    double rateLevyForTerm(const AmerBrokerCarrierInput& in) const;
    double rateDiscount(const AmerBrokerCarrierInput& in) const;
    double rateBrokerage(const AmerBrokerCarrierInput& in) const;
    double rateLoadingByClass(const AmerBrokerCarrierInput& in) const;
    double rateSurchargeByAge(const AmerBrokerCarrierInput& in) const;
    double rateExcessForPeril(const AmerBrokerCarrierInput& in) const;
    double rateLoadingByAge(const AmerBrokerCarrierInput& in) const;
    double rateCommissionForPeril(const AmerBrokerCarrierInput& in) const;
    double rateCommissionByClass(const AmerBrokerCarrierInput& in) const;
    double rateLevyByClass(const AmerBrokerCarrierInput& in) const;
    double rateReserveForPeril(const AmerBrokerCarrierInput& in) const;
    double rateExcessByClass(const AmerBrokerCarrierInput& in) const;
    std::vector<std::string> validate(const AmerBrokerCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
