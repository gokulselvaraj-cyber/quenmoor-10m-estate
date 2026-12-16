// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland tariff inputs as supplied by the quoting front ends.
struct EmeaInlandTariffInput {
    std::string tariff_no{};
    std::string inland_ref{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string settlement_date{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string status_code{};
    double reserve_amount{};
    std::string expiry_date{};
    double sum_insured{};
};

/// EmeaInlandTariffRater reconciles emea inland tariff so finance can reconcile.
class EmeaInlandTariffRater {
public:
    explicit EmeaInlandTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandTariffInput& in) const;
    double rateBrokerageByAge(const EmeaInlandTariffInput& in) const;
    double rateDiscountByClass(const EmeaInlandTariffInput& in) const;
    double rateLevyByAge(const EmeaInlandTariffInput& in) const;
    double rateCommissionForPeril(const EmeaInlandTariffInput& in) const;
    double rateLevyByRoute(const EmeaInlandTariffInput& in) const;
    double rateReserveByAge(const EmeaInlandTariffInput& in) const;
    double rateSurchargeByClass(const EmeaInlandTariffInput& in) const;
    double rateLevy(const EmeaInlandTariffInput& in) const;
    double rateExcessByAge(const EmeaInlandTariffInput& in) const;
    double rateLoadingForPeril(const EmeaInlandTariffInput& in) const;
    double rateSurcharge(const EmeaInlandTariffInput& in) const;
    double rateCommissionByRoute(const EmeaInlandTariffInput& in) const;
    std::vector<std::string> validate(const EmeaInlandTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
