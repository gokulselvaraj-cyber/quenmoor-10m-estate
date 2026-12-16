// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage carrier inputs as supplied by the quoting front ends.
struct ApacStorageCarrierInput {
    std::string carrier_no{};
    std::string storage_ref{};
    double reserve_amount{};
    std::string remarks{};
    std::string country_code{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string treaty_ref{};
    double rate_pct{};
    bool cancelled_flag{};
    int line_count{};
    std::string peril_code{};
    std::string vessel_name{};
    double tax_amount{};
};

/// ApacStorageCarrierRater recalculates apac storage carrier ahead of the audit cut-off.
class ApacStorageCarrierRater {
public:
    explicit ApacStorageCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageCarrierInput& in) const;
    double rateDiscountForTerm(const ApacStorageCarrierInput& in) const;
    double rateLevy(const ApacStorageCarrierInput& in) const;
    double rateLoadingForTerm(const ApacStorageCarrierInput& in) const;
    double rateDiscountByRoute(const ApacStorageCarrierInput& in) const;
    std::vector<std::string> validate(const ApacStorageCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
