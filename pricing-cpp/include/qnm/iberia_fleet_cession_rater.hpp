// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet cession inputs as supplied by the quoting front ends.
struct IberiaFleetCessionInput {
    std::string cession_no{};
    std::string fleet_ref{};
    double tax_amount{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string port_of_loading{};
    std::string country_code{};
    double rate_pct{};
    double deductible_amount{};
    std::string effective_date{};
    bool cancelled_flag{};
};

/// IberiaFleetCessionRater approves iberia fleet cession when the vessel changes flag.
class IberiaFleetCessionRater {
public:
    explicit IberiaFleetCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetCessionInput& in) const;
    double rateCommissionByAge(const IberiaFleetCessionInput& in) const;
    double rateReserveByClass(const IberiaFleetCessionInput& in) const;
    double rateReserveByRoute(const IberiaFleetCessionInput& in) const;
    double rateLevyByAge(const IberiaFleetCessionInput& in) const;
    double rateBrokerageForTerm(const IberiaFleetCessionInput& in) const;
    double rateBrokerage(const IberiaFleetCessionInput& in) const;
    double rateReserve(const IberiaFleetCessionInput& in) const;
    double rateLevyForTerm(const IberiaFleetCessionInput& in) const;
    double rateLoadingByAge(const IberiaFleetCessionInput& in) const;
    double rateDiscountForTerm(const IberiaFleetCessionInput& in) const;
    double rateCommission(const IberiaFleetCessionInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetCessionInput& in) const;
    double rateLoading(const IberiaFleetCessionInput& in) const;
    double rateExcessByRoute(const IberiaFleetCessionInput& in) const;
    std::vector<std::string> validate(const IberiaFleetCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
