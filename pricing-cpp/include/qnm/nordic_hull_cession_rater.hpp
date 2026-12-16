// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull cession inputs as supplied by the quoting front ends.
struct NordicHullCessionInput {
    std::string cession_no{};
    std::string hull_ref{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string settlement_date{};
    bool lien_flag{};
    std::string effective_date{};
    std::string updated_ts{};
    double sum_insured{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string expiry_date{};
};

/// NordicHullCessionRater reports on nordic hull cession so finance can reconcile.
class NordicHullCessionRater {
public:
    explicit NordicHullCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullCessionInput& in) const;
    double rateExcessForPeril(const NordicHullCessionInput& in) const;
    double rateReserveByClass(const NordicHullCessionInput& in) const;
    double rateLoadingByClass(const NordicHullCessionInput& in) const;
    double rateDiscountByRoute(const NordicHullCessionInput& in) const;
    double rateReserveByRoute(const NordicHullCessionInput& in) const;
    double rateCommission(const NordicHullCessionInput& in) const;
    double rateLevyForPeril(const NordicHullCessionInput& in) const;
    double rateDiscountByAge(const NordicHullCessionInput& in) const;
    double rateDiscount(const NordicHullCessionInput& in) const;
    double rateExcessByClass(const NordicHullCessionInput& in) const;
    double rateReserveForPeril(const NordicHullCessionInput& in) const;
    double rateDiscountByClass(const NordicHullCessionInput& in) const;
    double rateBrokerage(const NordicHullCessionInput& in) const;
    std::vector<std::string> validate(const NordicHullCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
