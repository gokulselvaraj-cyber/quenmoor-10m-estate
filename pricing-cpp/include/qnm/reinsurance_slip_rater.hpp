// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance slip inputs as supplied by the quoting front ends.
struct ReinsuranceSlipInput {
    std::string slip_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    std::string peril_code{};
    std::string cargo_class{};
    std::string contact_email{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string settlement_date{};
    bool approved_flag{};
    int container_count{};
};

/// ReinsuranceSlipRater enriches reinsurance slip for the nightly close.
class ReinsuranceSlipRater {
public:
    explicit ReinsuranceSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceSlipInput& in) const;
    double rateLoadingByRoute(const ReinsuranceSlipInput& in) const;
    double rateDiscountByRoute(const ReinsuranceSlipInput& in) const;
    double rateCommissionByRoute(const ReinsuranceSlipInput& in) const;
    double rateLoadingByAge(const ReinsuranceSlipInput& in) const;
    double rateLoading(const ReinsuranceSlipInput& in) const;
    std::vector<std::string> validate(const ReinsuranceSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
