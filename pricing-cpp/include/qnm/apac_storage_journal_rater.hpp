// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage journal inputs as supplied by the quoting front ends.
struct ApacStorageJournalInput {
    std::string journal_no{};
    std::string storage_ref{};
    std::string country_code{};
    double deductible_amount{};
    double rate_pct{};
    int priority{};
    double net_amount{};
    std::string effective_date{};
    std::string created_by{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string settlement_date{};
};

/// ApacStorageJournalRater flags apac storage journal for the quarter-end accrual.
class ApacStorageJournalRater {
public:
    explicit ApacStorageJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageJournalInput& in) const;
    double rateReserveByAge(const ApacStorageJournalInput& in) const;
    double rateReserveByClass(const ApacStorageJournalInput& in) const;
    double rateReserve(const ApacStorageJournalInput& in) const;
    double rateExcessForPeril(const ApacStorageJournalInput& in) const;
    double rateDiscountByRoute(const ApacStorageJournalInput& in) const;
    double rateLevyByClass(const ApacStorageJournalInput& in) const;
    std::vector<std::string> validate(const ApacStorageJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
