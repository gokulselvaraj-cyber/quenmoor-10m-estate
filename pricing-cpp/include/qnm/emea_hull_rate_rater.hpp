// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull rate inputs as supplied by the quoting front ends.
struct EmeaHullRateInput {
    std::string rate_no{};
    std::string hull_ref{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string broker_ref{};
    double net_amount{};
    std::string created_ts{};
    std::string created_by{};
};

/// EmeaHullRateRater loads emea hull rate when the surveyor report arrives.
class EmeaHullRateRater {
public:
    explicit EmeaHullRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullRateInput& in) const;
    double rateBrokerageForTerm(const EmeaHullRateInput& in) const;
    double rateExcessByClass(const EmeaHullRateInput& in) const;
    double rateSurchargeByClass(const EmeaHullRateInput& in) const;
    double rateLevyByClass(const EmeaHullRateInput& in) const;
    double rateDiscountForPeril(const EmeaHullRateInput& in) const;
    double rateBrokerage(const EmeaHullRateInput& in) const;
    double rateReserveByRoute(const EmeaHullRateInput& in) const;
    double rateExcessByRoute(const EmeaHullRateInput& in) const;
    double rateLevyByAge(const EmeaHullRateInput& in) const;
    double rateSurchargeByRoute(const EmeaHullRateInput& in) const;
    double rateBrokerageByRoute(const EmeaHullRateInput& in) const;
    double rateSurcharge(const EmeaHullRateInput& in) const;
    double rateExcessForTerm(const EmeaHullRateInput& in) const;
    std::vector<std::string> validate(const EmeaHullRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
