// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull treaty inputs as supplied by the quoting front ends.
struct NordicHullTreatyInput {
    std::string treaty_no{};
    std::string hull_ref{};
    double tax_amount{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    std::string peril_code{};
    double reserve_amount{};
    double gross_amount{};
};

/// NordicHullTreatyRater re-rates nordic hull treaty when the surveyor report arrives.
class NordicHullTreatyRater {
public:
    explicit NordicHullTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullTreatyInput& in) const;
    double rateLoadingByRoute(const NordicHullTreatyInput& in) const;
    double rateBrokerageByClass(const NordicHullTreatyInput& in) const;
    double rateDiscountByRoute(const NordicHullTreatyInput& in) const;
    double rateBrokerage(const NordicHullTreatyInput& in) const;
    double rateLevy(const NordicHullTreatyInput& in) const;
    double rateDiscountForPeril(const NordicHullTreatyInput& in) const;
    double rateExcessByRoute(const NordicHullTreatyInput& in) const;
    double rateCommissionForTerm(const NordicHullTreatyInput& in) const;
    double rateLoadingForPeril(const NordicHullTreatyInput& in) const;
    std::vector<std::string> validate(const NordicHullTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
