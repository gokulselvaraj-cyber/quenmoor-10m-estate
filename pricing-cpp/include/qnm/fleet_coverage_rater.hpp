// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet coverage inputs as supplied by the quoting front ends.
struct FleetCoverageInput {
    std::string coverage_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string port_of_loading{};
    double tax_amount{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string contact_email{};
    std::string updated_ts{};
    int priority{};
    std::string remarks{};
};

/// FleetCoverageRater re-rates fleet coverage so finance can reconcile.
class FleetCoverageRater {
public:
    explicit FleetCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetCoverageInput& in) const;
    double rateReserveForTerm(const FleetCoverageInput& in) const;
    double rateLevyByAge(const FleetCoverageInput& in) const;
    double rateExcessByRoute(const FleetCoverageInput& in) const;
    double rateLoadingForTerm(const FleetCoverageInput& in) const;
    double rateExcessByAge(const FleetCoverageInput& in) const;
    double rateBrokerageByAge(const FleetCoverageInput& in) const;
    double rateDiscountForPeril(const FleetCoverageInput& in) const;
    double rateExcessForPeril(const FleetCoverageInput& in) const;
    double rateDiscount(const FleetCoverageInput& in) const;
    double rateDiscountByAge(const FleetCoverageInput& in) const;
    double rateLevyByRoute(const FleetCoverageInput& in) const;
    double rateExcess(const FleetCoverageInput& in) const;
    double rateReserveForPeril(const FleetCoverageInput& in) const;
    std::vector<std::string> validate(const FleetCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
