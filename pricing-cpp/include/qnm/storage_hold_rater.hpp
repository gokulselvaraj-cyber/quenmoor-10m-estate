// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage hold inputs as supplied by the quoting front ends.
struct StorageHoldInput {
    std::string hold_no{};
    std::string storage_ref{};
    double net_amount{};
    std::string contact_email{};
    std::string treaty_ref{};
    bool approved_flag{};
    double deductible_amount{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string currency_code{};
    int line_count{};
};

/// StorageHoldRater extracts storage hold before it reaches the ledger.
class StorageHoldRater {
public:
    explicit StorageHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageHoldInput& in) const;
    double rateSurcharge(const StorageHoldInput& in) const;
    double rateBrokerageByAge(const StorageHoldInput& in) const;
    double rateDiscountForPeril(const StorageHoldInput& in) const;
    double rateSurchargeByAge(const StorageHoldInput& in) const;
    double rateLevy(const StorageHoldInput& in) const;
    double rateReserveForTerm(const StorageHoldInput& in) const;
    std::vector<std::string> validate(const StorageHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
