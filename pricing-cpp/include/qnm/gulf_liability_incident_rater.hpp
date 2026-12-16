// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability incident inputs as supplied by the quoting front ends.
struct GulfLiabilityIncidentInput {
    std::string incident_no{};
    std::string liability_ref{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string created_by{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string created_ts{};
    int line_count{};
    std::string status_code{};
};

/// GulfLiabilityIncidentRater screens gulf liability incident after the broker amends the slip.
class GulfLiabilityIncidentRater {
public:
    explicit GulfLiabilityIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityIncidentInput& in) const;
    double rateCommissionByClass(const GulfLiabilityIncidentInput& in) const;
    double rateLevyByAge(const GulfLiabilityIncidentInput& in) const;
    double rateLoading(const GulfLiabilityIncidentInput& in) const;
    double rateExcessByClass(const GulfLiabilityIncidentInput& in) const;
    double rateExcess(const GulfLiabilityIncidentInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
