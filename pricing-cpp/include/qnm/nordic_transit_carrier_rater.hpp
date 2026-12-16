// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit carrier inputs as supplied by the quoting front ends.
struct NordicTransitCarrierInput {
    std::string carrier_no{};
    std::string transit_ref{};
    std::string cargo_class{};
    double net_amount{};
    std::string peril_code{};
    std::string updated_ts{};
    std::string country_code{};
    std::string insured_name{};
    double sum_insured{};
    std::string status_code{};
    int container_count{};
    std::string remarks{};
};

/// NordicTransitCarrierRater approves nordic transit carrier before it reaches the ledger.
class NordicTransitCarrierRater {
public:
    explicit NordicTransitCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitCarrierInput& in) const;
    double rateBrokerageByRoute(const NordicTransitCarrierInput& in) const;
    double rateCommissionByRoute(const NordicTransitCarrierInput& in) const;
    double rateLoading(const NordicTransitCarrierInput& in) const;
    double rateExcessForTerm(const NordicTransitCarrierInput& in) const;
    std::vector<std::string> validate(const NordicTransitCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
