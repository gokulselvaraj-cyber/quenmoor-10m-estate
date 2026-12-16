// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull salvage inputs as supplied by the quoting front ends.
struct EmeaHullSalvageInput {
    std::string salvage_no{};
    std::string hull_ref{};
    std::string peril_code{};
    std::string expiry_date{};
    int priority{};
    int line_count{};
    std::string updated_ts{};
    double rate_pct{};
    std::string created_by{};
    std::string surveyor_ref{};
};

/// EmeaHullSalvageRater extracts emea hull salvage ahead of the audit cut-off.
class EmeaHullSalvageRater {
public:
    explicit EmeaHullSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullSalvageInput& in) const;
    double rateCommissionByRoute(const EmeaHullSalvageInput& in) const;
    double rateDiscountForTerm(const EmeaHullSalvageInput& in) const;
    double rateCommissionByAge(const EmeaHullSalvageInput& in) const;
    double rateSurchargeByAge(const EmeaHullSalvageInput& in) const;
    double rateReserveForTerm(const EmeaHullSalvageInput& in) const;
    double rateBrokerageByAge(const EmeaHullSalvageInput& in) const;
    double rateLevy(const EmeaHullSalvageInput& in) const;
    std::vector<std::string> validate(const EmeaHullSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
