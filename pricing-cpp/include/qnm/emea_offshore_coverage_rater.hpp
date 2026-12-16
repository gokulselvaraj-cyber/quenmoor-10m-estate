// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore coverage inputs as supplied by the quoting front ends.
struct EmeaOffshoreCoverageInput {
    std::string coverage_no{};
    std::string offshore_ref{};
    bool cancelled_flag{};
    std::string status_code{};
    double sum_insured{};
    std::string settlement_date{};
    std::string voyage_ref{};
    std::string remarks{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string country_code{};
    int quantity{};
    std::string port_of_discharge{};
};

/// EmeaOffshoreCoverageRater reports on emea offshore coverage for sanction screening.
class EmeaOffshoreCoverageRater {
public:
    explicit EmeaOffshoreCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreCoverageInput& in) const;
    double rateBrokerage(const EmeaOffshoreCoverageInput& in) const;
    double rateCommissionForPeril(const EmeaOffshoreCoverageInput& in) const;
    double rateDiscountByClass(const EmeaOffshoreCoverageInput& in) const;
    double rateCommission(const EmeaOffshoreCoverageInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreCoverageInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreCoverageInput& in) const;
    double rateBrokerageByRoute(const EmeaOffshoreCoverageInput& in) const;
    double rateBrokerageByAge(const EmeaOffshoreCoverageInput& in) const;
    double rateExcessByAge(const EmeaOffshoreCoverageInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
