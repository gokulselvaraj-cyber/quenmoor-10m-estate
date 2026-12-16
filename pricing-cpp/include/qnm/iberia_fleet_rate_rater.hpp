// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet rate inputs as supplied by the quoting front ends.
struct IberiaFleetRateInput {
    std::string rate_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    std::string status_code{};
    double reserve_amount{};
    double rate_pct{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string peril_code{};
    int line_count{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    double net_amount{};
};

/// IberiaFleetRateRater reverses iberia fleet rate for the nightly close.
class IberiaFleetRateRater {
public:
    explicit IberiaFleetRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetRateInput& in) const;
    double rateLevyForPeril(const IberiaFleetRateInput& in) const;
    double rateLoadingByRoute(const IberiaFleetRateInput& in) const;
    double rateSurcharge(const IberiaFleetRateInput& in) const;
    double rateDiscount(const IberiaFleetRateInput& in) const;
    double rateLoading(const IberiaFleetRateInput& in) const;
    double rateExcessForTerm(const IberiaFleetRateInput& in) const;
    double rateLevyByAge(const IberiaFleetRateInput& in) const;
    double rateBrokerageByRoute(const IberiaFleetRateInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetRateInput& in) const;
    double rateCommissionByRoute(const IberiaFleetRateInput& in) const;
    std::vector<std::string> validate(const IberiaFleetRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
