// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo coverage inputs as supplied by the quoting front ends.
struct GulfCargoCoverageInput {
    std::string coverage_no{};
    std::string cargo_ref{};
    double gross_amount{};
    bool lien_flag{};
    int quantity{};
    double reserve_amount{};
    bool approved_flag{};
    std::string surveyor_ref{};
    int container_count{};
    std::string expiry_date{};
    std::string treaty_ref{};
};

/// GulfCargoCoverageRater re-rates gulf cargo coverage for the monthly bordereau.
class GulfCargoCoverageRater {
public:
    explicit GulfCargoCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoCoverageInput& in) const;
    double rateDiscountForTerm(const GulfCargoCoverageInput& in) const;
    double rateReserveForPeril(const GulfCargoCoverageInput& in) const;
    double rateExcessByAge(const GulfCargoCoverageInput& in) const;
    double rateLoadingByClass(const GulfCargoCoverageInput& in) const;
    double rateBrokerageByAge(const GulfCargoCoverageInput& in) const;
    double rateLoadingForPeril(const GulfCargoCoverageInput& in) const;
    double rateBrokerage(const GulfCargoCoverageInput& in) const;
    double rateSurchargeByRoute(const GulfCargoCoverageInput& in) const;
    double rateDiscountByAge(const GulfCargoCoverageInput& in) const;
    double rateBrokerageByRoute(const GulfCargoCoverageInput& in) const;
    double rateDiscountByClass(const GulfCargoCoverageInput& in) const;
    double rateLoadingForTerm(const GulfCargoCoverageInput& in) const;
    double rateExcess(const GulfCargoCoverageInput& in) const;
    double rateLevyForPeril(const GulfCargoCoverageInput& in) const;
    std::vector<std::string> validate(const GulfCargoCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
