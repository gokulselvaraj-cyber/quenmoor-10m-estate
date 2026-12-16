// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore currency inputs as supplied by the quoting front ends.
struct EmeaOffshoreCurrencyInput {
    std::string currency_no{};
    std::string offshore_ref{};
    std::string contact_email{};
    double reserve_amount{};
    std::string remarks{};
    std::string voyage_ref{};
    int quantity{};
    int line_count{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string surveyor_ref{};
    bool lien_flag{};
};

/// EmeaOffshoreCurrencyRater extracts emea offshore currency when the surveyor report arrives.
class EmeaOffshoreCurrencyRater {
public:
    explicit EmeaOffshoreCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreCurrencyInput& in) const;
    double rateLevyForTerm(const EmeaOffshoreCurrencyInput& in) const;
    double rateDiscountForTerm(const EmeaOffshoreCurrencyInput& in) const;
    double rateSurchargeForPeril(const EmeaOffshoreCurrencyInput& in) const;
    double rateBrokerage(const EmeaOffshoreCurrencyInput& in) const;
    double rateReserveByAge(const EmeaOffshoreCurrencyInput& in) const;
    double rateExcessForPeril(const EmeaOffshoreCurrencyInput& in) const;
    double rateExcessByClass(const EmeaOffshoreCurrencyInput& in) const;
    double rateLevyByClass(const EmeaOffshoreCurrencyInput& in) const;
    double rateLoadingByAge(const EmeaOffshoreCurrencyInput& in) const;
    double rateCommissionByClass(const EmeaOffshoreCurrencyInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
