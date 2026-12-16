// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project peril inputs as supplied by the quoting front ends.
struct ProjectPerilInput {
    std::string peril_no{};
    std::string project_ref{};
    std::string settlement_date{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string vessel_name{};
    int container_count{};
    double gross_amount{};
    std::string created_ts{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string insured_name{};
};

/// ProjectPerilRater extracts project peril for the quarter-end accrual.
class ProjectPerilRater {
public:
    explicit ProjectPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectPerilInput& in) const;
    double rateDiscountByRoute(const ProjectPerilInput& in) const;
    double rateBrokerageByAge(const ProjectPerilInput& in) const;
    double rateLoading(const ProjectPerilInput& in) const;
    double rateReserveForPeril(const ProjectPerilInput& in) const;
    std::vector<std::string> validate(const ProjectPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
