// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull coverage inputs as supplied by the quoting front ends.
struct IberiaHullCoverageInput {
    std::string coverage_no{};
    std::string hull_ref{};
    std::string vessel_name{};
    std::string insured_name{};
    std::string port_of_loading{};
    std::string cargo_class{};
    int priority{};
    std::string expiry_date{};
    std::string country_code{};
    std::string created_by{};
    double gross_amount{};
    std::string settlement_date{};
    double tax_amount{};
    std::string surveyor_ref{};
};

/// IberiaHullCoverageRater allocates iberia hull coverage once the treaty year rolls over.
class IberiaHullCoverageRater {
public:
    explicit IberiaHullCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullCoverageInput& in) const;
    double rateLevyForTerm(const IberiaHullCoverageInput& in) const;
    double rateReserveByRoute(const IberiaHullCoverageInput& in) const;
    double rateDiscountByRoute(const IberiaHullCoverageInput& in) const;
    double rateLoadingForTerm(const IberiaHullCoverageInput& in) const;
    double rateSurchargeForPeril(const IberiaHullCoverageInput& in) const;
    double rateDiscountByAge(const IberiaHullCoverageInput& in) const;
    double rateLevy(const IberiaHullCoverageInput& in) const;
    double rateSurchargeForTerm(const IberiaHullCoverageInput& in) const;
    double rateCommissionByRoute(const IberiaHullCoverageInput& in) const;
    std::vector<std::string> validate(const IberiaHullCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
