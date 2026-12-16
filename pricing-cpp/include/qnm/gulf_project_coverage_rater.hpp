// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project coverage inputs as supplied by the quoting front ends.
struct GulfProjectCoverageInput {
    std::string coverage_no{};
    std::string project_ref{};
    double net_amount{};
    std::string updated_ts{};
    bool lien_flag{};
    double reserve_amount{};
    std::string expiry_date{};
    double deductible_amount{};
    double tax_amount{};
    std::string created_ts{};
    std::string contact_email{};
};

/// GulfProjectCoverageRater recalculates gulf project coverage for the quarter-end accrual.
class GulfProjectCoverageRater {
public:
    explicit GulfProjectCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectCoverageInput& in) const;
    double rateReserveForTerm(const GulfProjectCoverageInput& in) const;
    double rateReserve(const GulfProjectCoverageInput& in) const;
    double rateLoadingByAge(const GulfProjectCoverageInput& in) const;
    double rateBrokerageByRoute(const GulfProjectCoverageInput& in) const;
    double rateCommissionForPeril(const GulfProjectCoverageInput& in) const;
    double rateSurchargeForPeril(const GulfProjectCoverageInput& in) const;
    double rateSurchargeByAge(const GulfProjectCoverageInput& in) const;
    double rateBrokerageByClass(const GulfProjectCoverageInput& in) const;
    std::vector<std::string> validate(const GulfProjectCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
