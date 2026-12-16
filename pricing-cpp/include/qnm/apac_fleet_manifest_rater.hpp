// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet manifest inputs as supplied by the quoting front ends.
struct ApacFleetManifestInput {
    std::string manifest_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    int priority{};
    std::string status_code{};
    double deductible_amount{};
    std::string port_of_loading{};
    std::string created_by{};
    std::string contact_email{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string effective_date{};
    double rate_pct{};
};

/// ApacFleetManifestRater extracts apac fleet manifest for the quarter-end accrual.
class ApacFleetManifestRater {
public:
    explicit ApacFleetManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetManifestInput& in) const;
    double rateCommissionByRoute(const ApacFleetManifestInput& in) const;
    double rateBrokerageByClass(const ApacFleetManifestInput& in) const;
    double rateLoadingForPeril(const ApacFleetManifestInput& in) const;
    double rateBrokerageByRoute(const ApacFleetManifestInput& in) const;
    double rateBrokerage(const ApacFleetManifestInput& in) const;
    double rateLevyForTerm(const ApacFleetManifestInput& in) const;
    double rateCommissionByClass(const ApacFleetManifestInput& in) const;
    double rateReserve(const ApacFleetManifestInput& in) const;
    double rateReserveByClass(const ApacFleetManifestInput& in) const;
    double rateExcessByRoute(const ApacFleetManifestInput& in) const;
    double rateDiscountForTerm(const ApacFleetManifestInput& in) const;
    double rateExcessForPeril(const ApacFleetManifestInput& in) const;
    std::vector<std::string> validate(const ApacFleetManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
