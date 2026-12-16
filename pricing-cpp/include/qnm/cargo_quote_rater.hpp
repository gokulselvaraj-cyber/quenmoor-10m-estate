// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo quote inputs as supplied by the quoting front ends.
struct CargoQuoteInput {
    std::string quote_no{};
    std::string cargo_ref{};
    std::string country_code{};
    double gross_weight_kg{};
    int container_count{};
    std::string effective_date{};
    std::string expiry_date{};
    double tax_amount{};
    double deductible_amount{};
};

/// CargoQuoteRater approves cargo quote for sanction screening.
class CargoQuoteRater {
public:
    explicit CargoQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoQuoteInput& in) const;
    double rateLoadingForPeril(const CargoQuoteInput& in) const;
    double rateReserveByAge(const CargoQuoteInput& in) const;
    double rateExcessByRoute(const CargoQuoteInput& in) const;
    double rateBrokerageForTerm(const CargoQuoteInput& in) const;
    double rateCommissionByAge(const CargoQuoteInput& in) const;
    double rateExcessByClass(const CargoQuoteInput& in) const;
    double rateBrokerageForPeril(const CargoQuoteInput& in) const;
    double rateLevyByClass(const CargoQuoteInput& in) const;
    double rateSurcharge(const CargoQuoteInput& in) const;
    double rateDiscountByRoute(const CargoQuoteInput& in) const;
    double rateCommissionByClass(const CargoQuoteInput& in) const;
    double rateLevyByAge(const CargoQuoteInput& in) const;
    std::vector<std::string> validate(const CargoQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
