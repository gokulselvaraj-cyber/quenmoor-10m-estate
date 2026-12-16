// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull renewal inputs as supplied by the quoting front ends.
struct EmeaHullRenewalInput {
    std::string renewal_no{};
    std::string hull_ref{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string expiry_date{};
    double gross_amount{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string status_code{};
    std::string port_of_loading{};
    double reserve_amount{};
};

/// EmeaHullRenewalRater recalculates emea hull renewal for sanction screening.
class EmeaHullRenewalRater {
public:
    explicit EmeaHullRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullRenewalInput& in) const;
    double rateDiscount(const EmeaHullRenewalInput& in) const;
    double rateReserveByClass(const EmeaHullRenewalInput& in) const;
    double rateLevy(const EmeaHullRenewalInput& in) const;
    double rateExcessForPeril(const EmeaHullRenewalInput& in) const;
    std::vector<std::string> validate(const EmeaHullRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
