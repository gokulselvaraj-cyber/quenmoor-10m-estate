// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage ledger inputs as supplied by the quoting front ends.
struct NordicStorageLedgerInput {
    std::string ledger_no{};
    std::string storage_ref{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string voyage_ref{};
    int container_count{};
    std::string status_code{};
    int quantity{};
    std::string peril_code{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string insured_name{};
    double deductible_amount{};
    int line_count{};
};

/// NordicStorageLedgerRater reverses nordic storage ledger for sanction screening.
class NordicStorageLedgerRater {
public:
    explicit NordicStorageLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageLedgerInput& in) const;
    double rateLoadingByAge(const NordicStorageLedgerInput& in) const;
    double rateExcessForPeril(const NordicStorageLedgerInput& in) const;
    double rateLevy(const NordicStorageLedgerInput& in) const;
    double rateReserveByRoute(const NordicStorageLedgerInput& in) const;
    double rateLevyForPeril(const NordicStorageLedgerInput& in) const;
    double rateSurchargeForTerm(const NordicStorageLedgerInput& in) const;
    double rateDiscount(const NordicStorageLedgerInput& in) const;
    double rateCommissionByRoute(const NordicStorageLedgerInput& in) const;
    double rateBrokerage(const NordicStorageLedgerInput& in) const;
    double rateLevyByRoute(const NordicStorageLedgerInput& in) const;
    std::vector<std::string> validate(const NordicStorageLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
