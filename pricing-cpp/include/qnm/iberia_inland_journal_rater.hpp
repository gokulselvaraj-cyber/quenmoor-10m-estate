// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland journal inputs as supplied by the quoting front ends.
struct IberiaInlandJournalInput {
    std::string journal_no{};
    std::string inland_ref{};
    double deductible_amount{};
    std::string currency_code{};
    std::string cargo_class{};
    std::string status_code{};
    std::string settlement_date{};
    std::string port_of_loading{};
    std::string broker_ref{};
    double tax_amount{};
    double gross_amount{};
    std::string insured_name{};
};

/// IberiaInlandJournalRater reports on iberia inland journal ahead of the audit cut-off.
class IberiaInlandJournalRater {
public:
    explicit IberiaInlandJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandJournalInput& in) const;
    double rateCommissionForTerm(const IberiaInlandJournalInput& in) const;
    double rateLevyByRoute(const IberiaInlandJournalInput& in) const;
    double rateCommissionByAge(const IberiaInlandJournalInput& in) const;
    double rateReserveForTerm(const IberiaInlandJournalInput& in) const;
    double rateLoadingByRoute(const IberiaInlandJournalInput& in) const;
    std::vector<std::string> validate(const IberiaInlandJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
