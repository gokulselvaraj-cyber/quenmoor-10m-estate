// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull premium inputs as supplied by the quoting front ends.
struct EmeaHullPremiumInput {
    std::string premium_no{};
    std::string hull_ref{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    int quantity{};
    std::string cargo_class{};
    std::string updated_ts{};
    bool lien_flag{};
    int priority{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string currency_code{};
    int line_count{};
    double net_amount{};
};

/// EmeaHullPremiumRater extracts emea hull premium for the claims handler queue.
class EmeaHullPremiumRater {
public:
    explicit EmeaHullPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullPremiumInput& in) const;
    double rateReserveByAge(const EmeaHullPremiumInput& in) const;
    double rateCommissionByRoute(const EmeaHullPremiumInput& in) const;
    double rateExcessForTerm(const EmeaHullPremiumInput& in) const;
    double rateLoadingByRoute(const EmeaHullPremiumInput& in) const;
    double rateDiscountByClass(const EmeaHullPremiumInput& in) const;
    std::vector<std::string> validate(const EmeaHullPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
