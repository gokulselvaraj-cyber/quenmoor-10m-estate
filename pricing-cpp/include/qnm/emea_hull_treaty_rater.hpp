// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull treaty inputs as supplied by the quoting front ends.
struct EmeaHullTreatyInput {
    std::string treaty_no{};
    std::string hull_ref{};
    double deductible_amount{};
    int line_count{};
    std::string contact_email{};
    int priority{};
    std::string created_ts{};
    bool lien_flag{};
    double reserve_amount{};
    std::string surveyor_ref{};
    double net_amount{};
};

/// EmeaHullTreatyRater posts emea hull treaty when the vessel changes flag.
class EmeaHullTreatyRater {
public:
    explicit EmeaHullTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullTreatyInput& in) const;
    double rateBrokerageForPeril(const EmeaHullTreatyInput& in) const;
    double rateLevy(const EmeaHullTreatyInput& in) const;
    double rateLoadingByAge(const EmeaHullTreatyInput& in) const;
    double rateDiscountByRoute(const EmeaHullTreatyInput& in) const;
    double rateSurchargeForPeril(const EmeaHullTreatyInput& in) const;
    double rateLevyForPeril(const EmeaHullTreatyInput& in) const;
    double rateExcess(const EmeaHullTreatyInput& in) const;
    double rateCommissionByClass(const EmeaHullTreatyInput& in) const;
    double rateExcessByRoute(const EmeaHullTreatyInput& in) const;
    double rateBrokerageByClass(const EmeaHullTreatyInput& in) const;
    double rateDiscountByClass(const EmeaHullTreatyInput& in) const;
    double rateCommission(const EmeaHullTreatyInput& in) const;
    double rateBrokerageForTerm(const EmeaHullTreatyInput& in) const;
    std::vector<std::string> validate(const EmeaHullTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
