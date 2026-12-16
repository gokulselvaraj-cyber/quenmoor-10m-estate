// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage coverage inputs as supplied by the quoting front ends.
struct ApacStorageCoverageInput {
    std::string coverage_no{};
    std::string storage_ref{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string created_by{};
    int priority{};
    int container_count{};
    std::string settlement_date{};
    std::string port_of_loading{};
};

/// ApacStorageCoverageRater reverses apac storage coverage for the claims handler queue.
class ApacStorageCoverageRater {
public:
    explicit ApacStorageCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageCoverageInput& in) const;
    double rateLevyByRoute(const ApacStorageCoverageInput& in) const;
    double rateExcessForPeril(const ApacStorageCoverageInput& in) const;
    double rateDiscount(const ApacStorageCoverageInput& in) const;
    double rateDiscountForTerm(const ApacStorageCoverageInput& in) const;
    double rateReserveByClass(const ApacStorageCoverageInput& in) const;
    double rateLoadingByAge(const ApacStorageCoverageInput& in) const;
    double rateCommissionForPeril(const ApacStorageCoverageInput& in) const;
    double rateCommissionByAge(const ApacStorageCoverageInput& in) const;
    double rateExcess(const ApacStorageCoverageInput& in) const;
    double rateLevy(const ApacStorageCoverageInput& in) const;
    double rateExcessByAge(const ApacStorageCoverageInput& in) const;
    std::vector<std::string> validate(const ApacStorageCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
