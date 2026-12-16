// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull voyage inputs as supplied by the quoting front ends.
struct EmeaHullVoyageInput {
    std::string voyage_no{};
    std::string hull_ref{};
    std::string voyage_ref{};
    int container_count{};
    double rate_pct{};
    double reserve_amount{};
    double deductible_amount{};
    bool approved_flag{};
    std::string treaty_ref{};
    int priority{};
};

/// EmeaHullVoyageRater posts emea hull voyage for the monthly bordereau.
class EmeaHullVoyageRater {
public:
    explicit EmeaHullVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullVoyageInput& in) const;
    double rateDiscountByRoute(const EmeaHullVoyageInput& in) const;
    double rateLevyByAge(const EmeaHullVoyageInput& in) const;
    double rateBrokerage(const EmeaHullVoyageInput& in) const;
    double rateSurchargeForPeril(const EmeaHullVoyageInput& in) const;
    double rateLevyByClass(const EmeaHullVoyageInput& in) const;
    std::vector<std::string> validate(const EmeaHullVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
