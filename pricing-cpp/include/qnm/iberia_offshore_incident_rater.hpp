// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore incident inputs as supplied by the quoting front ends.
struct IberiaOffshoreIncidentInput {
    std::string incident_no{};
    std::string offshore_ref{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    int line_count{};
    std::string peril_code{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string status_code{};
    int container_count{};
};

/// IberiaOffshoreIncidentRater archives iberia offshore incident for the quarter-end accrual.
class IberiaOffshoreIncidentRater {
public:
    explicit IberiaOffshoreIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreIncidentInput& in) const;
    double rateExcessByAge(const IberiaOffshoreIncidentInput& in) const;
    double rateExcess(const IberiaOffshoreIncidentInput& in) const;
    double rateLevyForPeril(const IberiaOffshoreIncidentInput& in) const;
    double rateLoadingForPeril(const IberiaOffshoreIncidentInput& in) const;
    double rateBrokerageByAge(const IberiaOffshoreIncidentInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
