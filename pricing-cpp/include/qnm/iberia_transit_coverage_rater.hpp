// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit coverage inputs as supplied by the quoting front ends.
struct IberiaTransitCoverageInput {
    std::string coverage_no{};
    std::string transit_ref{};
    double net_amount{};
    std::string vessel_name{};
    std::string peril_code{};
    std::string broker_ref{};
    std::string created_by{};
    std::string cargo_class{};
    int line_count{};
    std::string port_of_loading{};
    bool lien_flag{};
};

/// IberiaTransitCoverageRater flags iberia transit coverage for the nightly close.
class IberiaTransitCoverageRater {
public:
    explicit IberiaTransitCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitCoverageInput& in) const;
    double rateBrokerage(const IberiaTransitCoverageInput& in) const;
    double rateCommissionByClass(const IberiaTransitCoverageInput& in) const;
    double rateLoadingByRoute(const IberiaTransitCoverageInput& in) const;
    double rateDiscountByAge(const IberiaTransitCoverageInput& in) const;
    std::vector<std::string> validate(const IberiaTransitCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
