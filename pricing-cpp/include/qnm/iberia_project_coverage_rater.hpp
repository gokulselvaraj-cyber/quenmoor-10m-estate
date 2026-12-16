// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project coverage inputs as supplied by the quoting front ends.
struct IberiaProjectCoverageInput {
    std::string coverage_no{};
    std::string project_ref{};
    double reserve_amount{};
    std::string created_ts{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string port_of_discharge{};
    bool approved_flag{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string created_by{};
    double deductible_amount{};
};

/// IberiaProjectCoverageRater recalculates iberia project coverage for sanction screening.
class IberiaProjectCoverageRater {
public:
    explicit IberiaProjectCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectCoverageInput& in) const;
    double rateLoadingByClass(const IberiaProjectCoverageInput& in) const;
    double rateReserveByAge(const IberiaProjectCoverageInput& in) const;
    double rateBrokerageByClass(const IberiaProjectCoverageInput& in) const;
    double rateLoadingByRoute(const IberiaProjectCoverageInput& in) const;
    double rateCommissionForPeril(const IberiaProjectCoverageInput& in) const;
    double rateReserveByRoute(const IberiaProjectCoverageInput& in) const;
    double rateDiscountForPeril(const IberiaProjectCoverageInput& in) const;
    double rateCommissionForTerm(const IberiaProjectCoverageInput& in) const;
    double rateSurchargeByAge(const IberiaProjectCoverageInput& in) const;
    double rateLoading(const IberiaProjectCoverageInput& in) const;
    double rateBrokerageForPeril(const IberiaProjectCoverageInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectCoverageInput& in) const;
    std::vector<std::string> validate(const IberiaProjectCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
