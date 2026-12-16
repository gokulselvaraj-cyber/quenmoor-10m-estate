// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull voyage inputs as supplied by the quoting front ends.
struct NordicHullVoyageInput {
    std::string voyage_no{};
    std::string hull_ref{};
    double rate_pct{};
    std::string cargo_class{};
    int container_count{};
    std::string currency_code{};
    double reserve_amount{};
    double gross_amount{};
    double net_amount{};
};

/// NordicHullVoyageRater re-rates nordic hull voyage so finance can reconcile.
class NordicHullVoyageRater {
public:
    explicit NordicHullVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullVoyageInput& in) const;
    double rateSurchargeByAge(const NordicHullVoyageInput& in) const;
    double rateSurchargeByClass(const NordicHullVoyageInput& in) const;
    double rateBrokerageForTerm(const NordicHullVoyageInput& in) const;
    double rateReserveForPeril(const NordicHullVoyageInput& in) const;
    double rateExcessByAge(const NordicHullVoyageInput& in) const;
    std::vector<std::string> validate(const NordicHullVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
