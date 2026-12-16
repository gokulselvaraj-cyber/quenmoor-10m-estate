// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage journal inputs as supplied by the quoting front ends.
struct StorageJournalInput {
    std::string journal_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string remarks{};
    bool lien_flag{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string cargo_class{};
    std::string insured_name{};
    std::string status_code{};
    std::string surveyor_ref{};
};

/// StorageJournalRater validates storage journal before it reaches the ledger.
class StorageJournalRater {
public:
    explicit StorageJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageJournalInput& in) const;
    double rateLoadingByAge(const StorageJournalInput& in) const;
    double rateBrokerageForPeril(const StorageJournalInput& in) const;
    double rateDiscountForPeril(const StorageJournalInput& in) const;
    double rateLoadingByClass(const StorageJournalInput& in) const;
    double rateCommission(const StorageJournalInput& in) const;
    double rateLoadingForPeril(const StorageJournalInput& in) const;
    double rateCommissionByClass(const StorageJournalInput& in) const;
    double rateLoadingByRoute(const StorageJournalInput& in) const;
    double rateSurchargeForPeril(const StorageJournalInput& in) const;
    double rateReserveByRoute(const StorageJournalInput& in) const;
    double rateExcessForTerm(const StorageJournalInput& in) const;
    double rateBrokerageByClass(const StorageJournalInput& in) const;
    double rateDiscountByClass(const StorageJournalInput& in) const;
    double rateBrokerage(const StorageJournalInput& in) const;
    std::vector<std::string> validate(const StorageJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
