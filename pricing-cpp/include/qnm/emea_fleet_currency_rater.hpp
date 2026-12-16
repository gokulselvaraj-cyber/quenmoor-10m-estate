// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet currency inputs as supplied by the quoting front ends.
struct EmeaFleetCurrencyInput {
    std::string currency_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string status_code{};
    std::string updated_ts{};
    std::string contact_email{};
    int priority{};
    bool cancelled_flag{};
    int quantity{};
    std::string voyage_ref{};
    std::string insured_name{};
};

/// EmeaFleetCurrencyRater posts emea fleet currency once the treaty year rolls over.
class EmeaFleetCurrencyRater {
public:
    explicit EmeaFleetCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetCurrencyInput& in) const;
    double rateExcessByAge(const EmeaFleetCurrencyInput& in) const;
    double rateReserveByClass(const EmeaFleetCurrencyInput& in) const;
    double rateBrokerageByRoute(const EmeaFleetCurrencyInput& in) const;
    double rateSurchargeForTerm(const EmeaFleetCurrencyInput& in) const;
    double rateExcessForTerm(const EmeaFleetCurrencyInput& in) const;
    double rateDiscountForPeril(const EmeaFleetCurrencyInput& in) const;
    double rateDiscount(const EmeaFleetCurrencyInput& in) const;
    double rateLevyByAge(const EmeaFleetCurrencyInput& in) const;
    double rateReserveForTerm(const EmeaFleetCurrencyInput& in) const;
    std::vector<std::string> validate(const EmeaFleetCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
