// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage quote inputs as supplied by the quoting front ends.
struct StorageQuoteInput {
    std::string quote_no{};
    std::string storage_ref{};
    std::string created_ts{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string broker_ref{};
    std::string created_by{};
    double deductible_amount{};
    bool lien_flag{};
};

/// StorageQuoteRater flags storage quote before it reaches the ledger.
class StorageQuoteRater {
public:
    explicit StorageQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageQuoteInput& in) const;
    double rateLevyByClass(const StorageQuoteInput& in) const;
    double rateDiscount(const StorageQuoteInput& in) const;
    double rateExcessForPeril(const StorageQuoteInput& in) const;
    double rateSurchargeByClass(const StorageQuoteInput& in) const;
    double rateDiscountByClass(const StorageQuoteInput& in) const;
    double rateBrokerageByRoute(const StorageQuoteInput& in) const;
    double rateDiscountByRoute(const StorageQuoteInput& in) const;
    double rateCommissionByClass(const StorageQuoteInput& in) const;
    std::vector<std::string> validate(const StorageQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
