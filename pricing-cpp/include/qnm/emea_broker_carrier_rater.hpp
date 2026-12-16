// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker carrier inputs as supplied by the quoting front ends.
struct EmeaBrokerCarrierInput {
    std::string carrier_no{};
    std::string broker_ref{};
    std::string country_code{};
    std::string contact_email{};
    double tax_amount{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string settlement_date{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string insured_name{};
};

/// EmeaBrokerCarrierRater allocates emea broker carrier after the broker amends the slip.
class EmeaBrokerCarrierRater {
public:
    explicit EmeaBrokerCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerCarrierInput& in) const;
    double rateLevyByRoute(const EmeaBrokerCarrierInput& in) const;
    double rateLoadingByAge(const EmeaBrokerCarrierInput& in) const;
    double rateLevy(const EmeaBrokerCarrierInput& in) const;
    double rateReserveByRoute(const EmeaBrokerCarrierInput& in) const;
    double rateSurchargeForTerm(const EmeaBrokerCarrierInput& in) const;
    double rateDiscountForPeril(const EmeaBrokerCarrierInput& in) const;
    double rateCommissionForTerm(const EmeaBrokerCarrierInput& in) const;
    double rateReserveByClass(const EmeaBrokerCarrierInput& in) const;
    double rateLevyForTerm(const EmeaBrokerCarrierInput& in) const;
    double rateExcessByClass(const EmeaBrokerCarrierInput& in) const;
    double rateLoadingByClass(const EmeaBrokerCarrierInput& in) const;
    double rateLevyForPeril(const EmeaBrokerCarrierInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
