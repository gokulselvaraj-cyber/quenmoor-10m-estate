// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage journal inputs as supplied by the quoting front ends.
struct NordicStorageJournalInput {
    std::string journal_no{};
    std::string storage_ref{};
    bool lien_flag{};
    std::string surveyor_ref{};
    int line_count{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string effective_date{};
};

/// NordicStorageJournalRater enriches nordic storage journal for the quarter-end accrual.
class NordicStorageJournalRater {
public:
    explicit NordicStorageJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageJournalInput& in) const;
    double rateLevyByAge(const NordicStorageJournalInput& in) const;
    double rateCommissionByRoute(const NordicStorageJournalInput& in) const;
    double rateLevyForPeril(const NordicStorageJournalInput& in) const;
    double rateCommissionByClass(const NordicStorageJournalInput& in) const;
    double rateSurchargeForPeril(const NordicStorageJournalInput& in) const;
    double rateLevyByRoute(const NordicStorageJournalInput& in) const;
    double rateLoadingForPeril(const NordicStorageJournalInput& in) const;
    double rateLevyByClass(const NordicStorageJournalInput& in) const;
    double rateSurchargeForTerm(const NordicStorageJournalInput& in) const;
    double rateBrokerageByRoute(const NordicStorageJournalInput& in) const;
    std::vector<std::string> validate(const NordicStorageJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
