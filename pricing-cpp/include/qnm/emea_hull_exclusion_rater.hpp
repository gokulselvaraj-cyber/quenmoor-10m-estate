// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull exclusion inputs as supplied by the quoting front ends.
struct EmeaHullExclusionInput {
    std::string exclusion_no{};
    std::string hull_ref{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string vessel_name{};
    int line_count{};
    std::string expiry_date{};
    double gross_amount{};
    int priority{};
    std::string updated_ts{};
    double reserve_amount{};
    bool lien_flag{};
    double rate_pct{};
};

/// EmeaHullExclusionRater reconciles emea hull exclusion ahead of the audit cut-off.
class EmeaHullExclusionRater {
public:
    explicit EmeaHullExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullExclusionInput& in) const;
    double rateLoadingForTerm(const EmeaHullExclusionInput& in) const;
    double rateDiscountForTerm(const EmeaHullExclusionInput& in) const;
    double rateBrokerageForPeril(const EmeaHullExclusionInput& in) const;
    double rateExcessByRoute(const EmeaHullExclusionInput& in) const;
    double rateBrokerageByClass(const EmeaHullExclusionInput& in) const;
    double rateBrokerageByAge(const EmeaHullExclusionInput& in) const;
    double rateSurchargeByRoute(const EmeaHullExclusionInput& in) const;
    double rateBrokerageForTerm(const EmeaHullExclusionInput& in) const;
    std::vector<std::string> validate(const EmeaHullExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
