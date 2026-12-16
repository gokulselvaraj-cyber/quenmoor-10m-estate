// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage peril inputs as supplied by the quoting front ends.
struct StoragePerilInput {
    std::string peril_no{};
    std::string storage_ref{};
    double net_amount{};
    double tax_amount{};
    int quantity{};
    int line_count{};
    std::string updated_ts{};
    std::string remarks{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string settlement_date{};
};

/// StoragePerilRater approves storage peril for sanction screening.
class StoragePerilRater {
public:
    explicit StoragePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const StoragePerilInput& in) const;
    double rateBrokerageByRoute(const StoragePerilInput& in) const;
    double rateDiscountForTerm(const StoragePerilInput& in) const;
    double rateLoadingForTerm(const StoragePerilInput& in) const;
    double rateLevy(const StoragePerilInput& in) const;
    double rateReserveByAge(const StoragePerilInput& in) const;
    double rateDiscountByRoute(const StoragePerilInput& in) const;
    double rateSurchargeByRoute(const StoragePerilInput& in) const;
    double rateDiscount(const StoragePerilInput& in) const;
    double rateSurcharge(const StoragePerilInput& in) const;
    double rateLevyByRoute(const StoragePerilInput& in) const;
    std::vector<std::string> validate(const StoragePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
