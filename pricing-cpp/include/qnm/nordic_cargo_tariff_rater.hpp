// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo tariff inputs as supplied by the quoting front ends.
struct NordicCargoTariffInput {
    std::string tariff_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    double tax_amount{};
    std::string currency_code{};
    bool lien_flag{};
    int quantity{};
    double rate_pct{};
    std::string vessel_name{};
    std::string surveyor_ref{};
};

/// NordicCargoTariffRater reports on nordic cargo tariff for the monthly bordereau.
class NordicCargoTariffRater {
public:
    explicit NordicCargoTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoTariffInput& in) const;
    double rateBrokerageForTerm(const NordicCargoTariffInput& in) const;
    double rateLevyForPeril(const NordicCargoTariffInput& in) const;
    double rateBrokerageForPeril(const NordicCargoTariffInput& in) const;
    double rateExcessByClass(const NordicCargoTariffInput& in) const;
    double rateSurchargeByAge(const NordicCargoTariffInput& in) const;
    double rateBrokerageByRoute(const NordicCargoTariffInput& in) const;
    double rateReserveForTerm(const NordicCargoTariffInput& in) const;
    double rateBrokerage(const NordicCargoTariffInput& in) const;
    double rateLevyByRoute(const NordicCargoTariffInput& in) const;
    double rateLoadingForTerm(const NordicCargoTariffInput& in) const;
    double rateSurchargeForTerm(const NordicCargoTariffInput& in) const;
    std::vector<std::string> validate(const NordicCargoTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
