// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project manifest inputs as supplied by the quoting front ends.
struct ApacProjectManifestInput {
    std::string manifest_no{};
    std::string project_ref{};
    std::string country_code{};
    std::string status_code{};
    std::string effective_date{};
    double reserve_amount{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string created_by{};
    std::string vessel_name{};
    std::string port_of_loading{};
};

/// ApacProjectManifestRater allocates apac project manifest for the quarter-end accrual.
class ApacProjectManifestRater {
public:
    explicit ApacProjectManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectManifestInput& in) const;
    double rateBrokerageByClass(const ApacProjectManifestInput& in) const;
    double rateBrokerageByAge(const ApacProjectManifestInput& in) const;
    double rateLevyByAge(const ApacProjectManifestInput& in) const;
    double rateReserveByRoute(const ApacProjectManifestInput& in) const;
    double rateDiscountForPeril(const ApacProjectManifestInput& in) const;
    std::vector<std::string> validate(const ApacProjectManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
