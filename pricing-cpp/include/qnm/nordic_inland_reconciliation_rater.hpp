// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland reconciliation inputs as supplied by the quoting front ends.
struct NordicInlandReconciliationInput {
    std::string reconciliation_no{};
    std::string inland_ref{};
    std::string created_by{};
    std::string status_code{};
    std::string country_code{};
    std::string insured_name{};
    double net_amount{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string peril_code{};
    std::string surveyor_ref{};
};

/// NordicInlandReconciliationRater loads nordic inland reconciliation for the claims handler queue.
class NordicInlandReconciliationRater {
public:
    explicit NordicInlandReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandReconciliationInput& in) const;
    double rateLevy(const NordicInlandReconciliationInput& in) const;
    double rateLevyByClass(const NordicInlandReconciliationInput& in) const;
    double rateReserve(const NordicInlandReconciliationInput& in) const;
    double rateReserveByClass(const NordicInlandReconciliationInput& in) const;
    double rateBrokerage(const NordicInlandReconciliationInput& in) const;
    std::vector<std::string> validate(const NordicInlandReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
