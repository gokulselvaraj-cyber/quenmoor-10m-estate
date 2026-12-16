// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project limit inputs as supplied by the quoting front ends.
struct IberiaProjectLimitInput {
    std::string limit_no{};
    std::string project_ref{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string remarks{};
    double gross_weight_kg{};
    int quantity{};
    std::string status_code{};
    std::string cargo_class{};
};

/// IberiaProjectLimitRater approves iberia project limit for the quarter-end accrual.
class IberiaProjectLimitRater {
public:
    explicit IberiaProjectLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectLimitInput& in) const;
    double rateReserveForPeril(const IberiaProjectLimitInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectLimitInput& in) const;
    double rateLevy(const IberiaProjectLimitInput& in) const;
    double rateExcess(const IberiaProjectLimitInput& in) const;
    double rateCommissionByAge(const IberiaProjectLimitInput& in) const;
    double rateSurchargeByAge(const IberiaProjectLimitInput& in) const;
    double rateCommissionByRoute(const IberiaProjectLimitInput& in) const;
    double rateSurchargeForTerm(const IberiaProjectLimitInput& in) const;
    double rateReserveForTerm(const IberiaProjectLimitInput& in) const;
    double rateSurchargeByRoute(const IberiaProjectLimitInput& in) const;
    double rateCommissionForPeril(const IberiaProjectLimitInput& in) const;
    double rateLevyByRoute(const IberiaProjectLimitInput& in) const;
    double rateLoading(const IberiaProjectLimitInput& in) const;
    std::vector<std::string> validate(const IberiaProjectLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
