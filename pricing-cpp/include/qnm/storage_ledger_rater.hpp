// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage ledger inputs as supplied by the quoting front ends.
struct StorageLedgerInput {
    std::string ledger_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    int container_count{};
    std::string port_of_loading{};
};

/// StorageLedgerRater enriches storage ledger for the claims handler queue.
class StorageLedgerRater {
public:
    explicit StorageLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageLedgerInput& in) const;
    double rateLevyByAge(const StorageLedgerInput& in) const;
    double rateReserveForTerm(const StorageLedgerInput& in) const;
    double rateDiscount(const StorageLedgerInput& in) const;
    double rateLevy(const StorageLedgerInput& in) const;
    double rateLoadingByRoute(const StorageLedgerInput& in) const;
    double rateDiscountByAge(const StorageLedgerInput& in) const;
    double rateExcessByClass(const StorageLedgerInput& in) const;
    double rateSurchargeForPeril(const StorageLedgerInput& in) const;
    double rateExcessByAge(const StorageLedgerInput& in) const;
    std::vector<std::string> validate(const StorageLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
