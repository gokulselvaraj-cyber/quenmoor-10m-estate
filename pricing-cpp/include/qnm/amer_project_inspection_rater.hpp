// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project inspection inputs as supplied by the quoting front ends.
struct AmerProjectInspectionInput {
    std::string inspection_no{};
    std::string project_ref{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    double deductible_amount{};
    int line_count{};
    double rate_pct{};
    double reserve_amount{};
    double tax_amount{};
    std::string expiry_date{};
    std::string broker_ref{};
};

/// AmerProjectInspectionRater reverses amer project inspection for the nightly close.
class AmerProjectInspectionRater {
public:
    explicit AmerProjectInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectInspectionInput& in) const;
    double rateCommissionByRoute(const AmerProjectInspectionInput& in) const;
    double rateLevyByRoute(const AmerProjectInspectionInput& in) const;
    double rateExcessByAge(const AmerProjectInspectionInput& in) const;
    double rateReserveByClass(const AmerProjectInspectionInput& in) const;
    double rateCommissionForTerm(const AmerProjectInspectionInput& in) const;
    double rateBrokerageForTerm(const AmerProjectInspectionInput& in) const;
    double rateLevy(const AmerProjectInspectionInput& in) const;
    double rateDiscountForPeril(const AmerProjectInspectionInput& in) const;
    double rateLoadingByClass(const AmerProjectInspectionInput& in) const;
    double rateBrokerageForPeril(const AmerProjectInspectionInput& in) const;
    double rateExcessForPeril(const AmerProjectInspectionInput& in) const;
    double rateBrokerage(const AmerProjectInspectionInput& in) const;
    std::vector<std::string> validate(const AmerProjectInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
