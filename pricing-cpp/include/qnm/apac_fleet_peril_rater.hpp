// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet peril inputs as supplied by the quoting front ends.
struct ApacFleetPerilInput {
    std::string peril_no{};
    std::string fleet_ref{};
    double gross_weight_kg{};
    std::string vessel_name{};
    double deductible_amount{};
    double reserve_amount{};
    int container_count{};
    double sum_insured{};
    std::string contact_email{};
    std::string effective_date{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string created_by{};
};

/// ApacFleetPerilRater allocates apac fleet peril for the quarter-end accrual.
class ApacFleetPerilRater {
public:
    explicit ApacFleetPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetPerilInput& in) const;
    double rateCommissionForTerm(const ApacFleetPerilInput& in) const;
    double rateReserveByClass(const ApacFleetPerilInput& in) const;
    double rateLoadingForPeril(const ApacFleetPerilInput& in) const;
    double rateLoadingByClass(const ApacFleetPerilInput& in) const;
    double rateReserveByRoute(const ApacFleetPerilInput& in) const;
    double rateLoadingForTerm(const ApacFleetPerilInput& in) const;
    std::vector<std::string> validate(const ApacFleetPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
