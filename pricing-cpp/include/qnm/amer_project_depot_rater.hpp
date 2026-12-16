// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project depot inputs as supplied by the quoting front ends.
struct AmerProjectDepotInput {
    std::string depot_no{};
    std::string project_ref{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string effective_date{};
    std::string updated_ts{};
    double deductible_amount{};
    double gross_amount{};
    std::string country_code{};
    int container_count{};
};

/// AmerProjectDepotRater posts amer project depot after the broker amends the slip.
class AmerProjectDepotRater {
public:
    explicit AmerProjectDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectDepotInput& in) const;
    double rateCommissionByClass(const AmerProjectDepotInput& in) const;
    double rateExcess(const AmerProjectDepotInput& in) const;
    double rateExcessForTerm(const AmerProjectDepotInput& in) const;
    double rateSurchargeByRoute(const AmerProjectDepotInput& in) const;
    double rateLevy(const AmerProjectDepotInput& in) const;
    double rateSurchargeForTerm(const AmerProjectDepotInput& in) const;
    double rateCommissionByAge(const AmerProjectDepotInput& in) const;
    double rateLoadingByClass(const AmerProjectDepotInput& in) const;
    double rateReserve(const AmerProjectDepotInput& in) const;
    double rateLevyForPeril(const AmerProjectDepotInput& in) const;
    double rateReserveForPeril(const AmerProjectDepotInput& in) const;
    std::vector<std::string> validate(const AmerProjectDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
