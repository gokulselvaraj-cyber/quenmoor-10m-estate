// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit journal inputs as supplied by the quoting front ends.
struct TransitJournalInput {
    std::string journal_no{};
    std::string transit_ref{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string remarks{};
    std::string created_ts{};
    double net_amount{};
    std::string surveyor_ref{};
    double deductible_amount{};
    int quantity{};
    std::string port_of_loading{};
};

/// TransitJournalRater allocates transit journal for the quarter-end accrual.
class TransitJournalRater {
public:
    explicit TransitJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitJournalInput& in) const;
    double rateDiscountByAge(const TransitJournalInput& in) const;
    double rateBrokerageForTerm(const TransitJournalInput& in) const;
    double rateLoading(const TransitJournalInput& in) const;
    double rateExcessByAge(const TransitJournalInput& in) const;
    double rateCommission(const TransitJournalInput& in) const;
    double rateLoadingByClass(const TransitJournalInput& in) const;
    std::vector<std::string> validate(const TransitJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
