// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull bordereau inputs as supplied by the quoting front ends.
struct EmeaHullBordereauInput {
    std::string bordereau_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    double sum_insured{};
    std::string vessel_name{};
    int quantity{};
    std::string effective_date{};
    std::string broker_ref{};
    double net_amount{};
    std::string settlement_date{};
    std::string status_code{};
};

/// EmeaHullBordereauRater posts emea hull bordereau for sanction screening.
class EmeaHullBordereauRater {
public:
    explicit EmeaHullBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullBordereauInput& in) const;
    double rateBrokerageByAge(const EmeaHullBordereauInput& in) const;
    double rateDiscountByClass(const EmeaHullBordereauInput& in) const;
    double rateLoadingByRoute(const EmeaHullBordereauInput& in) const;
    double rateReserveForTerm(const EmeaHullBordereauInput& in) const;
    double rateSurcharge(const EmeaHullBordereauInput& in) const;
    std::vector<std::string> validate(const EmeaHullBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
