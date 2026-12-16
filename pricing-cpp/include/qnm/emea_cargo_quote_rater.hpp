// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo quote inputs as supplied by the quoting front ends.
struct EmeaCargoQuoteInput {
    std::string quote_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string expiry_date{};
    int line_count{};
    std::string vessel_name{};
    double gross_amount{};
    bool approved_flag{};
    bool lien_flag{};
    std::string effective_date{};
    double reserve_amount{};
};

/// EmeaCargoQuoteRater validates emea cargo quote for sanction screening.
class EmeaCargoQuoteRater {
public:
    explicit EmeaCargoQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoQuoteInput& in) const;
    double rateReserveByRoute(const EmeaCargoQuoteInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoQuoteInput& in) const;
    double rateLevyForTerm(const EmeaCargoQuoteInput& in) const;
    double rateLoadingForPeril(const EmeaCargoQuoteInput& in) const;
    double rateSurchargeForTerm(const EmeaCargoQuoteInput& in) const;
    double rateDiscountByRoute(const EmeaCargoQuoteInput& in) const;
    double rateCommissionForPeril(const EmeaCargoQuoteInput& in) const;
    double rateReserveForPeril(const EmeaCargoQuoteInput& in) const;
    double rateReserveByAge(const EmeaCargoQuoteInput& in) const;
    double rateDiscountByClass(const EmeaCargoQuoteInput& in) const;
    double rateBrokerageForTerm(const EmeaCargoQuoteInput& in) const;
    double rateLevy(const EmeaCargoQuoteInput& in) const;
    std::vector<std::string> validate(const EmeaCargoQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
