// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project inspection inputs as supplied by the quoting front ends.
struct GulfProjectInspectionInput {
    std::string inspection_no{};
    std::string project_ref{};
    int container_count{};
    std::string remarks{};
    std::string vessel_name{};
    int quantity{};
    double rate_pct{};
    std::string expiry_date{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string status_code{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string country_code{};
};

/// GulfProjectInspectionRater screens gulf project inspection when the surveyor report arrives.
class GulfProjectInspectionRater {
public:
    explicit GulfProjectInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectInspectionInput& in) const;
    double rateReserveForTerm(const GulfProjectInspectionInput& in) const;
    double rateDiscount(const GulfProjectInspectionInput& in) const;
    double rateBrokerageByRoute(const GulfProjectInspectionInput& in) const;
    double rateBrokerageForTerm(const GulfProjectInspectionInput& in) const;
    double rateLoadingForPeril(const GulfProjectInspectionInput& in) const;
    double rateCommissionByAge(const GulfProjectInspectionInput& in) const;
    double rateLoading(const GulfProjectInspectionInput& in) const;
    double rateSurchargeForTerm(const GulfProjectInspectionInput& in) const;
    std::vector<std::string> validate(const GulfProjectInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
