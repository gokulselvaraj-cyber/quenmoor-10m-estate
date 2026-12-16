// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull peril inputs as supplied by the quoting front ends.
struct EmeaHullPerilInput {
    std::string peril_no{};
    std::string hull_ref{};
    std::string status_code{};
    std::string created_by{};
    double rate_pct{};
    std::string settlement_date{};
    std::string peril_code{};
    bool approved_flag{};
    std::string currency_code{};
    std::string contact_email{};
    std::string effective_date{};
    int priority{};
    std::string insured_name{};
    std::string vessel_name{};
};

/// EmeaHullPerilRater flags emea hull peril for the nightly close.
class EmeaHullPerilRater {
public:
    explicit EmeaHullPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullPerilInput& in) const;
    double rateLevyByClass(const EmeaHullPerilInput& in) const;
    double rateLevyByRoute(const EmeaHullPerilInput& in) const;
    double rateBrokerageForPeril(const EmeaHullPerilInput& in) const;
    double rateCommission(const EmeaHullPerilInput& in) const;
    double rateSurchargeByRoute(const EmeaHullPerilInput& in) const;
    double rateLevyByAge(const EmeaHullPerilInput& in) const;
    std::vector<std::string> validate(const EmeaHullPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
