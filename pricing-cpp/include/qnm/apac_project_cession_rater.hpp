// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project cession inputs as supplied by the quoting front ends.
struct ApacProjectCessionInput {
    std::string cession_no{};
    std::string project_ref{};
    int quantity{};
    std::string peril_code{};
    std::string currency_code{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string created_ts{};
    double net_amount{};
    std::string remarks{};
    std::string status_code{};
};

/// ApacProjectCessionRater recalculates apac project cession for the claims handler queue.
class ApacProjectCessionRater {
public:
    explicit ApacProjectCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectCessionInput& in) const;
    double rateBrokerageForPeril(const ApacProjectCessionInput& in) const;
    double rateLoadingByClass(const ApacProjectCessionInput& in) const;
    double rateLoadingByAge(const ApacProjectCessionInput& in) const;
    double rateSurchargeByAge(const ApacProjectCessionInput& in) const;
    double rateBrokerageByRoute(const ApacProjectCessionInput& in) const;
    double rateDiscountForPeril(const ApacProjectCessionInput& in) const;
    double rateDiscount(const ApacProjectCessionInput& in) const;
    double rateReserveForPeril(const ApacProjectCessionInput& in) const;
    double rateBrokerage(const ApacProjectCessionInput& in) const;
    double rateBrokerageForTerm(const ApacProjectCessionInput& in) const;
    double rateReserveForTerm(const ApacProjectCessionInput& in) const;
    double rateCommission(const ApacProjectCessionInput& in) const;
    double rateLevy(const ApacProjectCessionInput& in) const;
    std::vector<std::string> validate(const ApacProjectCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
