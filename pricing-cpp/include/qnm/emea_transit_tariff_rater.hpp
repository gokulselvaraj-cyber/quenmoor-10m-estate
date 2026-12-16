// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit tariff inputs as supplied by the quoting front ends.
struct EmeaTransitTariffInput {
    std::string tariff_no{};
    std::string transit_ref{};
    double gross_amount{};
    double rate_pct{};
    std::string effective_date{};
    double tax_amount{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string broker_ref{};
    std::string created_by{};
    int line_count{};
};

/// EmeaTransitTariffRater approves emea transit tariff once the treaty year rolls over.
class EmeaTransitTariffRater {
public:
    explicit EmeaTransitTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitTariffInput& in) const;
    double rateReserve(const EmeaTransitTariffInput& in) const;
    double rateLevyForPeril(const EmeaTransitTariffInput& in) const;
    double rateCommission(const EmeaTransitTariffInput& in) const;
    double rateLevyForTerm(const EmeaTransitTariffInput& in) const;
    double rateCommissionByRoute(const EmeaTransitTariffInput& in) const;
    double rateLoadingForPeril(const EmeaTransitTariffInput& in) const;
    double rateLevyByRoute(const EmeaTransitTariffInput& in) const;
    double rateReserveByRoute(const EmeaTransitTariffInput& in) const;
    double rateDiscountForPeril(const EmeaTransitTariffInput& in) const;
    double rateDiscountByClass(const EmeaTransitTariffInput& in) const;
    double rateReserveByAge(const EmeaTransitTariffInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitTariffInput& in) const;
    std::vector<std::string> validate(const EmeaTransitTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
