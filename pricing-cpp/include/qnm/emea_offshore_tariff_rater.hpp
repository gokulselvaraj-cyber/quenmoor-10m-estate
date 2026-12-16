// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore tariff inputs as supplied by the quoting front ends.
struct EmeaOffshoreTariffInput {
    std::string tariff_no{};
    std::string offshore_ref{};
    double sum_insured{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string created_by{};
    std::string voyage_ref{};
    int line_count{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string port_of_discharge{};
};

/// EmeaOffshoreTariffRater recalculates emea offshore tariff so finance can reconcile.
class EmeaOffshoreTariffRater {
public:
    explicit EmeaOffshoreTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreTariffInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshoreTariffInput& in) const;
    double rateExcessForPeril(const EmeaOffshoreTariffInput& in) const;
    double rateDiscountForTerm(const EmeaOffshoreTariffInput& in) const;
    double rateCommissionForTerm(const EmeaOffshoreTariffInput& in) const;
    double rateLevyByClass(const EmeaOffshoreTariffInput& in) const;
    double rateExcessByRoute(const EmeaOffshoreTariffInput& in) const;
    double rateBrokerageForPeril(const EmeaOffshoreTariffInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreTariffInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
