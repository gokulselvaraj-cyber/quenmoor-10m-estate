// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet coverage inputs as supplied by the quoting front ends.
struct AmerFleetCoverageInput {
    std::string coverage_no{};
    std::string fleet_ref{};
    int line_count{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string insured_name{};
    double gross_amount{};
    std::string remarks{};
    int priority{};
    std::string cargo_class{};
    int quantity{};
    double deductible_amount{};
};

/// AmerFleetCoverageRater reports on amer fleet coverage once the treaty year rolls over.
class AmerFleetCoverageRater {
public:
    explicit AmerFleetCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetCoverageInput& in) const;
    double rateSurchargeForTerm(const AmerFleetCoverageInput& in) const;
    double rateSurchargeByRoute(const AmerFleetCoverageInput& in) const;
    double rateLoadingByAge(const AmerFleetCoverageInput& in) const;
    double rateSurchargeByAge(const AmerFleetCoverageInput& in) const;
    double rateBrokerageForPeril(const AmerFleetCoverageInput& in) const;
    double rateLoadingByRoute(const AmerFleetCoverageInput& in) const;
    double rateCommissionByRoute(const AmerFleetCoverageInput& in) const;
    double rateReserveForTerm(const AmerFleetCoverageInput& in) const;
    double rateExcessByRoute(const AmerFleetCoverageInput& in) const;
    double rateSurcharge(const AmerFleetCoverageInput& in) const;
    double rateExcessByClass(const AmerFleetCoverageInput& in) const;
    double rateBrokerageByClass(const AmerFleetCoverageInput& in) const;
    std::vector<std::string> validate(const AmerFleetCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
