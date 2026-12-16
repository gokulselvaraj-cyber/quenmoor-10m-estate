// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet quote inputs as supplied by the quoting front ends.
struct EmeaFleetQuoteInput {
    std::string quote_no{};
    std::string fleet_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string country_code{};
    double gross_amount{};
    bool approved_flag{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string contact_email{};
    double rate_pct{};
    int line_count{};
    int priority{};
};

/// EmeaFleetQuoteRater validates emea fleet quote for sanction screening.
class EmeaFleetQuoteRater {
public:
    explicit EmeaFleetQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetQuoteInput& in) const;
    double rateLevyByRoute(const EmeaFleetQuoteInput& in) const;
    double rateBrokerageByAge(const EmeaFleetQuoteInput& in) const;
    double rateDiscount(const EmeaFleetQuoteInput& in) const;
    double rateSurchargeByClass(const EmeaFleetQuoteInput& in) const;
    double rateSurcharge(const EmeaFleetQuoteInput& in) const;
    double rateCommissionByAge(const EmeaFleetQuoteInput& in) const;
    double rateBrokerageForPeril(const EmeaFleetQuoteInput& in) const;
    double rateLoading(const EmeaFleetQuoteInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetQuoteInput& in) const;
    double rateReserveByClass(const EmeaFleetQuoteInput& in) const;
    double rateExcess(const EmeaFleetQuoteInput& in) const;
    double rateSurchargeForTerm(const EmeaFleetQuoteInput& in) const;
    std::vector<std::string> validate(const EmeaFleetQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
