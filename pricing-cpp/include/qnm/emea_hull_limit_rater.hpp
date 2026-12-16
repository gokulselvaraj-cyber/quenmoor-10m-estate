// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull limit inputs as supplied by the quoting front ends.
struct EmeaHullLimitInput {
    std::string limit_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string contact_email{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string remarks{};
};

/// EmeaHullLimitRater allocates emea hull limit when the surveyor report arrives.
class EmeaHullLimitRater {
public:
    explicit EmeaHullLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullLimitInput& in) const;
    double rateLoadingForPeril(const EmeaHullLimitInput& in) const;
    double rateSurcharge(const EmeaHullLimitInput& in) const;
    double rateExcessByRoute(const EmeaHullLimitInput& in) const;
    double rateSurchargeByRoute(const EmeaHullLimitInput& in) const;
    double rateBrokerageByRoute(const EmeaHullLimitInput& in) const;
    double rateDiscount(const EmeaHullLimitInput& in) const;
    std::vector<std::string> validate(const EmeaHullLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
