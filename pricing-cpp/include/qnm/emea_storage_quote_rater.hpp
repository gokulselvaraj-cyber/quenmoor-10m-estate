// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage quote inputs as supplied by the quoting front ends.
struct EmeaStorageQuoteInput {
    std::string quote_no{};
    std::string storage_ref{};
    int line_count{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string status_code{};
    double gross_amount{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string cargo_class{};
};

/// EmeaStorageQuoteRater re-rates emea storage quote after the broker amends the slip.
class EmeaStorageQuoteRater {
public:
    explicit EmeaStorageQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageQuoteInput& in) const;
    double rateSurchargeForTerm(const EmeaStorageQuoteInput& in) const;
    double rateLevyByClass(const EmeaStorageQuoteInput& in) const;
    double rateSurchargeByAge(const EmeaStorageQuoteInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageQuoteInput& in) const;
    double rateLevyByAge(const EmeaStorageQuoteInput& in) const;
    double rateLoadingByClass(const EmeaStorageQuoteInput& in) const;
    double rateLevy(const EmeaStorageQuoteInput& in) const;
    double rateLoadingForPeril(const EmeaStorageQuoteInput& in) const;
    double rateExcessByRoute(const EmeaStorageQuoteInput& in) const;
    double rateSurcharge(const EmeaStorageQuoteInput& in) const;
    double rateBrokerageByAge(const EmeaStorageQuoteInput& in) const;
    std::vector<std::string> validate(const EmeaStorageQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
