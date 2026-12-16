// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance journal inputs as supplied by the quoting front ends.
struct ReinsuranceJournalInput {
    std::string journal_no{};
    std::string reinsurance_ref{};
    std::string updated_ts{};
    double deductible_amount{};
    double gross_amount{};
    std::string treaty_ref{};
    int container_count{};
    std::string effective_date{};
    std::string insured_name{};
    double net_amount{};
};

/// ReinsuranceJournalRater flags reinsurance journal for the nightly close.
class ReinsuranceJournalRater {
public:
    explicit ReinsuranceJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceJournalInput& in) const;
    double rateDiscountByClass(const ReinsuranceJournalInput& in) const;
    double rateExcessForTerm(const ReinsuranceJournalInput& in) const;
    double rateCommissionForTerm(const ReinsuranceJournalInput& in) const;
    double rateLoadingByAge(const ReinsuranceJournalInput& in) const;
    double rateReserveForPeril(const ReinsuranceJournalInput& in) const;
    double rateReserveByClass(const ReinsuranceJournalInput& in) const;
    std::vector<std::string> validate(const ReinsuranceJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
