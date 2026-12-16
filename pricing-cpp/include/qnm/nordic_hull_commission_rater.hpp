// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull commission inputs as supplied by the quoting front ends.
struct NordicHullCommissionInput {
    std::string commission_no{};
    std::string hull_ref{};
    std::string status_code{};
    std::string broker_ref{};
    double tax_amount{};
    std::string vessel_name{};
    std::string country_code{};
    int line_count{};
    double rate_pct{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string contact_email{};
    double deductible_amount{};
};

/// NordicHullCommissionRater reverses nordic hull commission for the quarter-end accrual.
class NordicHullCommissionRater {
public:
    explicit NordicHullCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullCommissionInput& in) const;
    double rateLoadingByAge(const NordicHullCommissionInput& in) const;
    double rateBrokerageByRoute(const NordicHullCommissionInput& in) const;
    double rateCommissionByClass(const NordicHullCommissionInput& in) const;
    double rateExcessByRoute(const NordicHullCommissionInput& in) const;
    double rateSurchargeForTerm(const NordicHullCommissionInput& in) const;
    double rateExcess(const NordicHullCommissionInput& in) const;
    double rateLevyByRoute(const NordicHullCommissionInput& in) const;
    double rateLoadingForPeril(const NordicHullCommissionInput& in) const;
    std::vector<std::string> validate(const NordicHullCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
