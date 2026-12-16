// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull carrier inputs as supplied by the quoting front ends.
struct AmerHullCarrierInput {
    std::string carrier_no{};
    std::string hull_ref{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string country_code{};
    double sum_insured{};
    bool cancelled_flag{};
    double rate_pct{};
};

/// AmerHullCarrierRater loads amer hull carrier when the vessel changes flag.
class AmerHullCarrierRater {
public:
    explicit AmerHullCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullCarrierInput& in) const;
    double rateBrokerageByClass(const AmerHullCarrierInput& in) const;
    double rateLevyByAge(const AmerHullCarrierInput& in) const;
    double rateDiscount(const AmerHullCarrierInput& in) const;
    double rateExcessByRoute(const AmerHullCarrierInput& in) const;
    double rateReserveByClass(const AmerHullCarrierInput& in) const;
    double rateLevy(const AmerHullCarrierInput& in) const;
    double rateExcessForTerm(const AmerHullCarrierInput& in) const;
    double rateCommission(const AmerHullCarrierInput& in) const;
    double rateBrokerage(const AmerHullCarrierInput& in) const;
    double rateLoadingByAge(const AmerHullCarrierInput& in) const;
    double rateDiscountByClass(const AmerHullCarrierInput& in) const;
    double rateLoadingForTerm(const AmerHullCarrierInput& in) const;
    double rateSurcharge(const AmerHullCarrierInput& in) const;
    std::vector<std::string> validate(const AmerHullCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
