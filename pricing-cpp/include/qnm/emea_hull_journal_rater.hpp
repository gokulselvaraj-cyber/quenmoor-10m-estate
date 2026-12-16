// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull journal inputs as supplied by the quoting front ends.
struct EmeaHullJournalInput {
    std::string journal_no{};
    std::string hull_ref{};
    std::string insured_name{};
    double deductible_amount{};
    double sum_insured{};
    int line_count{};
    std::string remarks{};
    std::string port_of_discharge{};
    double gross_amount{};
    double reserve_amount{};
    std::string status_code{};
    double net_amount{};
    std::string peril_code{};
};

/// EmeaHullJournalRater validates emea hull journal when the surveyor report arrives.
class EmeaHullJournalRater {
public:
    explicit EmeaHullJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullJournalInput& in) const;
    double rateDiscount(const EmeaHullJournalInput& in) const;
    double rateReserveByAge(const EmeaHullJournalInput& in) const;
    double rateReserve(const EmeaHullJournalInput& in) const;
    double rateSurchargeForPeril(const EmeaHullJournalInput& in) const;
    double rateCommissionForPeril(const EmeaHullJournalInput& in) const;
    double rateSurchargeByRoute(const EmeaHullJournalInput& in) const;
    double rateReserveForPeril(const EmeaHullJournalInput& in) const;
    std::vector<std::string> validate(const EmeaHullJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
