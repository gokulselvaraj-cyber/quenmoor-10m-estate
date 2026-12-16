// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project coverage inputs as supplied by the quoting front ends.
struct NordicProjectCoverageInput {
    std::string coverage_no{};
    std::string project_ref{};
    std::string currency_code{};
    bool lien_flag{};
    int priority{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string remarks{};
    double reserve_amount{};
};

/// NordicProjectCoverageRater flags nordic project coverage for the monthly bordereau.
class NordicProjectCoverageRater {
public:
    explicit NordicProjectCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectCoverageInput& in) const;
    double rateLevyByAge(const NordicProjectCoverageInput& in) const;
    double rateReserveByAge(const NordicProjectCoverageInput& in) const;
    double rateBrokerageForPeril(const NordicProjectCoverageInput& in) const;
    double rateCommissionByRoute(const NordicProjectCoverageInput& in) const;
    std::vector<std::string> validate(const NordicProjectCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
