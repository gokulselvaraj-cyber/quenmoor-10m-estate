// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project coverage inputs as supplied by the quoting front ends.
struct AmerProjectCoverageInput {
    std::string coverage_no{};
    std::string project_ref{};
    int priority{};
    std::string updated_ts{};
    int quantity{};
    double reserve_amount{};
    std::string settlement_date{};
    double deductible_amount{};
    int container_count{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string currency_code{};
    bool lien_flag{};
};

/// AmerProjectCoverageRater recalculates amer project coverage ahead of the audit cut-off.
class AmerProjectCoverageRater {
public:
    explicit AmerProjectCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectCoverageInput& in) const;
    double rateLevyByAge(const AmerProjectCoverageInput& in) const;
    double rateBrokerageForPeril(const AmerProjectCoverageInput& in) const;
    double rateLoadingByRoute(const AmerProjectCoverageInput& in) const;
    double rateReserveByClass(const AmerProjectCoverageInput& in) const;
    double rateReserve(const AmerProjectCoverageInput& in) const;
    std::vector<std::string> validate(const AmerProjectCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
