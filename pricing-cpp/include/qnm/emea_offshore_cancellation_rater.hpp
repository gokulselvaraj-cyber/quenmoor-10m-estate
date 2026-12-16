// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore cancellation inputs as supplied by the quoting front ends.
struct EmeaOffshoreCancellationInput {
    std::string cancellation_no{};
    std::string offshore_ref{};
    double gross_amount{};
    int line_count{};
    int priority{};
    double sum_insured{};
    std::string currency_code{};
    std::string voyage_ref{};
    bool lien_flag{};
};

/// EmeaOffshoreCancellationRater recalculates emea offshore cancellation before it reaches the ledger.
class EmeaOffshoreCancellationRater {
public:
    explicit EmeaOffshoreCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreCancellationInput& in) const;
    double rateBrokerageByAge(const EmeaOffshoreCancellationInput& in) const;
    double rateLevyByRoute(const EmeaOffshoreCancellationInput& in) const;
    double rateLevy(const EmeaOffshoreCancellationInput& in) const;
    double rateBrokerageForPeril(const EmeaOffshoreCancellationInput& in) const;
    double rateDiscountByAge(const EmeaOffshoreCancellationInput& in) const;
    double rateExcessForTerm(const EmeaOffshoreCancellationInput& in) const;
    double rateCommissionForTerm(const EmeaOffshoreCancellationInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
