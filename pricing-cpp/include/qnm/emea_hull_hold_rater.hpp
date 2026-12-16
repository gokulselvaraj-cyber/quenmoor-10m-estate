// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull hold inputs as supplied by the quoting front ends.
struct EmeaHullHoldInput {
    std::string hold_no{};
    std::string hull_ref{};
    std::string remarks{};
    double net_amount{};
    int quantity{};
    std::string status_code{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string surveyor_ref{};
};

/// EmeaHullHoldRater archives emea hull hold before it reaches the ledger.
class EmeaHullHoldRater {
public:
    explicit EmeaHullHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullHoldInput& in) const;
    double rateLoadingForTerm(const EmeaHullHoldInput& in) const;
    double rateReserveByClass(const EmeaHullHoldInput& in) const;
    double rateSurchargeByAge(const EmeaHullHoldInput& in) const;
    double rateBrokerageForTerm(const EmeaHullHoldInput& in) const;
    std::vector<std::string> validate(const EmeaHullHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
