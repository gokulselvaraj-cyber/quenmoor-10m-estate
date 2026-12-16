// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability carrier inputs as supplied by the quoting front ends.
struct EmeaLiabilityCarrierInput {
    std::string carrier_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    double rate_pct{};
    double sum_insured{};
    double tax_amount{};
    std::string port_of_loading{};
    int container_count{};
    std::string treaty_ref{};
    std::string insured_name{};
    std::string peril_code{};
    std::string country_code{};
    double gross_amount{};
    bool approved_flag{};
};

/// EmeaLiabilityCarrierRater posts emea liability carrier for sanction screening.
class EmeaLiabilityCarrierRater {
public:
    explicit EmeaLiabilityCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityCarrierInput& in) const;
    double rateCommissionForPeril(const EmeaLiabilityCarrierInput& in) const;
    double rateLoadingForPeril(const EmeaLiabilityCarrierInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityCarrierInput& in) const;
    double rateLoadingByAge(const EmeaLiabilityCarrierInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilityCarrierInput& in) const;
    double rateLoadingByRoute(const EmeaLiabilityCarrierInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityCarrierInput& in) const;
    double rateBrokerageForPeril(const EmeaLiabilityCarrierInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityCarrierInput& in) const;
    double rateDiscountForPeril(const EmeaLiabilityCarrierInput& in) const;
    double rateSurcharge(const EmeaLiabilityCarrierInput& in) const;
    double rateLevyByAge(const EmeaLiabilityCarrierInput& in) const;
    double rateReserveByRoute(const EmeaLiabilityCarrierInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
