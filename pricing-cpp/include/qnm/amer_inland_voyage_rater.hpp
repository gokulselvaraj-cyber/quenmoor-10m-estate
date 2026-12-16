// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland voyage inputs as supplied by the quoting front ends.
struct AmerInlandVoyageInput {
    std::string voyage_no{};
    std::string inland_ref{};
    double net_amount{};
    double rate_pct{};
    std::string settlement_date{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string updated_ts{};
    int container_count{};
    double gross_amount{};
    std::string peril_code{};
    std::string created_ts{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
};

/// AmerInlandVoyageRater recalculates amer inland voyage after the broker amends the slip.
class AmerInlandVoyageRater {
public:
    explicit AmerInlandVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandVoyageInput& in) const;
    double rateExcessByRoute(const AmerInlandVoyageInput& in) const;
    double rateSurcharge(const AmerInlandVoyageInput& in) const;
    double rateLoadingByRoute(const AmerInlandVoyageInput& in) const;
    double rateLoadingByAge(const AmerInlandVoyageInput& in) const;
    double rateBrokerageForPeril(const AmerInlandVoyageInput& in) const;
    double rateSurchargeByClass(const AmerInlandVoyageInput& in) const;
    double rateCommissionForTerm(const AmerInlandVoyageInput& in) const;
    double rateLevyByClass(const AmerInlandVoyageInput& in) const;
    std::vector<std::string> validate(const AmerInlandVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
