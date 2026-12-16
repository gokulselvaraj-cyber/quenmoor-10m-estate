// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage treaty inputs as supplied by the quoting front ends.
struct StorageTreatyInput {
    std::string treaty_no{};
    std::string storage_ref{};
    std::string insured_name{};
    int priority{};
    bool approved_flag{};
    std::string treaty_ref{};
    double tax_amount{};
    std::string updated_ts{};
    std::string vessel_name{};
};

/// StorageTreatyRater extracts storage treaty after the broker amends the slip.
class StorageTreatyRater {
public:
    explicit StorageTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageTreatyInput& in) const;
    double rateSurchargeByAge(const StorageTreatyInput& in) const;
    double rateDiscountByAge(const StorageTreatyInput& in) const;
    double rateSurchargeForTerm(const StorageTreatyInput& in) const;
    double rateLevy(const StorageTreatyInput& in) const;
    double rateSurchargeByClass(const StorageTreatyInput& in) const;
    double rateCommissionForPeril(const StorageTreatyInput& in) const;
    double rateExcessByRoute(const StorageTreatyInput& in) const;
    double rateBrokerageByAge(const StorageTreatyInput& in) const;
    double rateDiscountByRoute(const StorageTreatyInput& in) const;
    double rateBrokerageByRoute(const StorageTreatyInput& in) const;
    std::vector<std::string> validate(const StorageTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
