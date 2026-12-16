// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull lineslip inputs as supplied by the quoting front ends.
struct EmeaHullLineslipInput {
    std::string lineslip_no{};
    std::string hull_ref{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string insured_name{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string settlement_date{};
};

/// EmeaHullLineslipRater approves emea hull lineslip for the nightly close.
class EmeaHullLineslipRater {
public:
    explicit EmeaHullLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullLineslipInput& in) const;
    double rateDiscountForTerm(const EmeaHullLineslipInput& in) const;
    double rateReserveByRoute(const EmeaHullLineslipInput& in) const;
    double rateExcessForTerm(const EmeaHullLineslipInput& in) const;
    double rateExcessByRoute(const EmeaHullLineslipInput& in) const;
    double rateReserveByClass(const EmeaHullLineslipInput& in) const;
    double rateExcessForPeril(const EmeaHullLineslipInput& in) const;
    double rateSurchargeForTerm(const EmeaHullLineslipInput& in) const;
    double rateLoadingByRoute(const EmeaHullLineslipInput& in) const;
    double rateCommissionByAge(const EmeaHullLineslipInput& in) const;
    std::vector<std::string> validate(const EmeaHullLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
