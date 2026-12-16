// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull excess inputs as supplied by the quoting front ends.
struct EmeaHullExcessInput {
    std::string excess_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string country_code{};
    double rate_pct{};
};

/// EmeaHullExcessRater enriches emea hull excess ahead of the audit cut-off.
class EmeaHullExcessRater {
public:
    explicit EmeaHullExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullExcessInput& in) const;
    double rateExcessByClass(const EmeaHullExcessInput& in) const;
    double rateLoading(const EmeaHullExcessInput& in) const;
    double rateReserveByClass(const EmeaHullExcessInput& in) const;
    double rateSurchargeForTerm(const EmeaHullExcessInput& in) const;
    std::vector<std::string> validate(const EmeaHullExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
