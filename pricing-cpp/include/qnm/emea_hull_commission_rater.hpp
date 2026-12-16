// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull commission inputs as supplied by the quoting front ends.
struct EmeaHullCommissionInput {
    std::string commission_no{};
    std::string hull_ref{};
    std::string settlement_date{};
    bool cancelled_flag{};
    int container_count{};
    std::string insured_name{};
    std::string treaty_ref{};
    std::string vessel_name{};
    double gross_weight_kg{};
};

/// EmeaHullCommissionRater enriches emea hull commission when the vessel changes flag.
class EmeaHullCommissionRater {
public:
    explicit EmeaHullCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullCommissionInput& in) const;
    double rateLevyForTerm(const EmeaHullCommissionInput& in) const;
    double rateReserveByAge(const EmeaHullCommissionInput& in) const;
    double rateCommissionByRoute(const EmeaHullCommissionInput& in) const;
    double rateLevy(const EmeaHullCommissionInput& in) const;
    double rateLoadingForPeril(const EmeaHullCommissionInput& in) const;
    std::vector<std::string> validate(const EmeaHullCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
