// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland coverage inputs as supplied by the quoting front ends.
struct IberiaInlandCoverageInput {
    std::string coverage_no{};
    std::string inland_ref{};
    std::string effective_date{};
    std::string created_by{};
    double reserve_amount{};
    std::string currency_code{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    std::string country_code{};
};

/// IberiaInlandCoverageRater screens iberia inland coverage for the monthly bordereau.
class IberiaInlandCoverageRater {
public:
    explicit IberiaInlandCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandCoverageInput& in) const;
    double rateLevyForPeril(const IberiaInlandCoverageInput& in) const;
    double rateDiscountByClass(const IberiaInlandCoverageInput& in) const;
    double rateLevyByClass(const IberiaInlandCoverageInput& in) const;
    double rateReserveByAge(const IberiaInlandCoverageInput& in) const;
    double rateLevyByRoute(const IberiaInlandCoverageInput& in) const;
    double rateReserveForPeril(const IberiaInlandCoverageInput& in) const;
    double rateBrokerageByRoute(const IberiaInlandCoverageInput& in) const;
    double rateLevyForTerm(const IberiaInlandCoverageInput& in) const;
    double rateReserveForTerm(const IberiaInlandCoverageInput& in) const;
    double rateSurchargeForTerm(const IberiaInlandCoverageInput& in) const;
    std::vector<std::string> validate(const IberiaInlandCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
