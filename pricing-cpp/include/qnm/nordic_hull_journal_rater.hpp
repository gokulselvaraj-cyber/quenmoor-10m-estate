// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull journal inputs as supplied by the quoting front ends.
struct NordicHullJournalInput {
    std::string journal_no{};
    std::string hull_ref{};
    std::string created_by{};
    double net_amount{};
    std::string cargo_class{};
    int quantity{};
    std::string treaty_ref{};
    std::string status_code{};
    double rate_pct{};
    double deductible_amount{};
    double gross_amount{};
};

/// NordicHullJournalRater reverses nordic hull journal for the quarter-end accrual.
class NordicHullJournalRater {
public:
    explicit NordicHullJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullJournalInput& in) const;
    double rateLoading(const NordicHullJournalInput& in) const;
    double rateLevyByClass(const NordicHullJournalInput& in) const;
    double rateSurchargeForPeril(const NordicHullJournalInput& in) const;
    double rateDiscountByClass(const NordicHullJournalInput& in) const;
    double rateReserveForTerm(const NordicHullJournalInput& in) const;
    double rateReserveByClass(const NordicHullJournalInput& in) const;
    double rateLevyByRoute(const NordicHullJournalInput& in) const;
    double rateExcessByRoute(const NordicHullJournalInput& in) const;
    double rateSurchargeForTerm(const NordicHullJournalInput& in) const;
    double rateBrokerageForPeril(const NordicHullJournalInput& in) const;
    double rateCommissionForTerm(const NordicHullJournalInput& in) const;
    std::vector<std::string> validate(const NordicHullJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
