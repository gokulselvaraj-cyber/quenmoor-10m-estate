// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet cancellation inputs as supplied by the quoting front ends.
struct ApacFleetCancellationInput {
    std::string cancellation_no{};
    std::string fleet_ref{};
    std::string peril_code{};
    double reserve_amount{};
    std::string created_ts{};
    double deductible_amount{};
    std::string settlement_date{};
    double net_amount{};
    double tax_amount{};
    std::string port_of_discharge{};
    int quantity{};
    std::string contact_email{};
    double gross_weight_kg{};
    int container_count{};
};

/// ApacFleetCancellationRater screens apac fleet cancellation ahead of the audit cut-off.
class ApacFleetCancellationRater {
public:
    explicit ApacFleetCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetCancellationInput& in) const;
    double rateDiscountByClass(const ApacFleetCancellationInput& in) const;
    double rateLoadingForPeril(const ApacFleetCancellationInput& in) const;
    double rateDiscountForPeril(const ApacFleetCancellationInput& in) const;
    double rateLevy(const ApacFleetCancellationInput& in) const;
    std::vector<std::string> validate(const ApacFleetCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
