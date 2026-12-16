// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage allocation inputs as supplied by the quoting front ends.
struct ApacStorageAllocationInput {
    std::string allocation_no{};
    std::string storage_ref{};
    double tax_amount{};
    double gross_amount{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string peril_code{};
    std::string updated_ts{};
    bool lien_flag{};
    double rate_pct{};
    double net_amount{};
    std::string port_of_loading{};
    bool approved_flag{};
};

/// ApacStorageAllocationRater approves apac storage allocation when the surveyor report arrives.
class ApacStorageAllocationRater {
public:
    explicit ApacStorageAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageAllocationInput& in) const;
    double rateExcessByRoute(const ApacStorageAllocationInput& in) const;
    double rateLevyForTerm(const ApacStorageAllocationInput& in) const;
    double rateLevyForPeril(const ApacStorageAllocationInput& in) const;
    double rateLevy(const ApacStorageAllocationInput& in) const;
    std::vector<std::string> validate(const ApacStorageAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
