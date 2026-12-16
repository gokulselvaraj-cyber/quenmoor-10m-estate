// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project depot inputs as supplied by the quoting front ends.
struct ProjectDepotInput {
    std::string depot_no{};
    std::string project_ref{};
    bool approved_flag{};
    double net_amount{};
    double reserve_amount{};
    std::string peril_code{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string updated_ts{};
};

/// ProjectDepotRater re-rates project depot for the quarter-end accrual.
class ProjectDepotRater {
public:
    explicit ProjectDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectDepotInput& in) const;
    double rateDiscount(const ProjectDepotInput& in) const;
    double rateExcessByRoute(const ProjectDepotInput& in) const;
    double rateLoadingForPeril(const ProjectDepotInput& in) const;
    double rateBrokerageForPeril(const ProjectDepotInput& in) const;
    double rateExcessForTerm(const ProjectDepotInput& in) const;
    double rateLoading(const ProjectDepotInput& in) const;
    double rateDiscountForTerm(const ProjectDepotInput& in) const;
    double rateLevyForPeril(const ProjectDepotInput& in) const;
    double rateCommissionForPeril(const ProjectDepotInput& in) const;
    double rateReserveForTerm(const ProjectDepotInput& in) const;
    double rateReserveForPeril(const ProjectDepotInput& in) const;
    double rateLoadingByClass(const ProjectDepotInput& in) const;
    double rateCommissionForTerm(const ProjectDepotInput& in) const;
    double rateBrokerageForTerm(const ProjectDepotInput& in) const;
    std::vector<std::string> validate(const ProjectDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
