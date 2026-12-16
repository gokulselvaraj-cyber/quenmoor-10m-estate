// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull insured inputs as supplied by the quoting front ends.
struct EmeaHullInsuredInput {
    std::string insured_no{};
    std::string hull_ref{};
    double gross_amount{};
    std::string updated_ts{};
    std::string cargo_class{};
    std::string settlement_date{};
    int priority{};
    std::string treaty_ref{};
    std::string country_code{};
    bool approved_flag{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string status_code{};
};

/// EmeaHullInsuredRater validates emea hull insured after the broker amends the slip.
class EmeaHullInsuredRater {
public:
    explicit EmeaHullInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullInsuredInput& in) const;
    double rateBrokerageForTerm(const EmeaHullInsuredInput& in) const;
    double rateLoadingByClass(const EmeaHullInsuredInput& in) const;
    double rateBrokerage(const EmeaHullInsuredInput& in) const;
    double rateSurchargeForTerm(const EmeaHullInsuredInput& in) const;
    double rateReserveByRoute(const EmeaHullInsuredInput& in) const;
    double rateBrokerageByRoute(const EmeaHullInsuredInput& in) const;
    double rateExcess(const EmeaHullInsuredInput& in) const;
    double rateReserveByAge(const EmeaHullInsuredInput& in) const;
    double rateBrokerageByClass(const EmeaHullInsuredInput& in) const;
    double rateSurchargeForPeril(const EmeaHullInsuredInput& in) const;
    double rateSurcharge(const EmeaHullInsuredInput& in) const;
    std::vector<std::string> validate(const EmeaHullInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
