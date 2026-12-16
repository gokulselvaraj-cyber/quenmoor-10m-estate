// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability tariff inputs as supplied by the quoting front ends.
struct NordicLiabilityTariffInput {
    std::string tariff_no{};
    std::string liability_ref{};
    double reserve_amount{};
    std::string country_code{};
    int priority{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string effective_date{};
    double tax_amount{};
    std::string peril_code{};
    std::string surveyor_ref{};
};

/// NordicLiabilityTariffRater approves nordic liability tariff before it reaches the ledger.
class NordicLiabilityTariffRater {
public:
    explicit NordicLiabilityTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityTariffInput& in) const;
    double rateLoadingByAge(const NordicLiabilityTariffInput& in) const;
    double rateSurchargeByClass(const NordicLiabilityTariffInput& in) const;
    double rateExcessByClass(const NordicLiabilityTariffInput& in) const;
    double rateLevy(const NordicLiabilityTariffInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityTariffInput& in) const;
    double rateDiscount(const NordicLiabilityTariffInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
