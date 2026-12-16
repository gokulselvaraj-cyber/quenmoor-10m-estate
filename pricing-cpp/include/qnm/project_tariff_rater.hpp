// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project tariff inputs as supplied by the quoting front ends.
struct ProjectTariffInput {
    std::string tariff_no{};
    std::string project_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    int line_count{};
    double tax_amount{};
    std::string settlement_date{};
    int quantity{};
    std::string created_by{};
    std::string created_ts{};
    int priority{};
};

/// ProjectTariffRater reverses project tariff for the nightly close.
class ProjectTariffRater {
public:
    explicit ProjectTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectTariffInput& in) const;
    double rateCommission(const ProjectTariffInput& in) const;
    double rateDiscountByClass(const ProjectTariffInput& in) const;
    double rateLoadingByRoute(const ProjectTariffInput& in) const;
    double rateExcessByAge(const ProjectTariffInput& in) const;
    double rateReserveByClass(const ProjectTariffInput& in) const;
    double rateCommissionForTerm(const ProjectTariffInput& in) const;
    double rateSurchargeForTerm(const ProjectTariffInput& in) const;
    double rateExcessForPeril(const ProjectTariffInput& in) const;
    double rateExcess(const ProjectTariffInput& in) const;
    std::vector<std::string> validate(const ProjectTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
