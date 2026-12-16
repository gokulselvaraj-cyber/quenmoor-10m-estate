// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project inspection inputs as supplied by the quoting front ends.
struct IberiaProjectInspectionInput {
    std::string inspection_no{};
    std::string project_ref{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string status_code{};
    int line_count{};
    std::string vessel_name{};
    std::string country_code{};
    double rate_pct{};
    double reserve_amount{};
    int quantity{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string peril_code{};
};

/// IberiaProjectInspectionRater validates iberia project inspection before it reaches the ledger.
class IberiaProjectInspectionRater {
public:
    explicit IberiaProjectInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectInspectionInput& in) const;
    double rateLoading(const IberiaProjectInspectionInput& in) const;
    double rateReserveByAge(const IberiaProjectInspectionInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectInspectionInput& in) const;
    double rateDiscountByRoute(const IberiaProjectInspectionInput& in) const;
    double rateCommissionByRoute(const IberiaProjectInspectionInput& in) const;
    double rateLoadingForPeril(const IberiaProjectInspectionInput& in) const;
    double rateBrokerage(const IberiaProjectInspectionInput& in) const;
    double rateBrokerageForPeril(const IberiaProjectInspectionInput& in) const;
    double rateLoadingByClass(const IberiaProjectInspectionInput& in) const;
    double rateReserveByClass(const IberiaProjectInspectionInput& in) const;
    double rateExcessByRoute(const IberiaProjectInspectionInput& in) const;
    std::vector<std::string> validate(const IberiaProjectInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
