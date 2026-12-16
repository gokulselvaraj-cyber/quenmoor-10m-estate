// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo journal inputs as supplied by the quoting front ends.
struct GulfCargoJournalInput {
    std::string journal_no{};
    std::string cargo_ref{};
    double tax_amount{};
    double deductible_amount{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string contact_email{};
    int line_count{};
    std::string treaty_ref{};
};

/// GulfCargoJournalRater reports on gulf cargo journal ahead of the audit cut-off.
class GulfCargoJournalRater {
public:
    explicit GulfCargoJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoJournalInput& in) const;
    double rateSurchargeByRoute(const GulfCargoJournalInput& in) const;
    double rateExcessForTerm(const GulfCargoJournalInput& in) const;
    double rateSurchargeForTerm(const GulfCargoJournalInput& in) const;
    double rateLoadingForPeril(const GulfCargoJournalInput& in) const;
    double rateReserveByRoute(const GulfCargoJournalInput& in) const;
    double rateLoadingByAge(const GulfCargoJournalInput& in) const;
    double rateReserveForTerm(const GulfCargoJournalInput& in) const;
    double rateBrokerageByClass(const GulfCargoJournalInput& in) const;
    double rateExcessForPeril(const GulfCargoJournalInput& in) const;
    double rateLevyForPeril(const GulfCargoJournalInput& in) const;
    double rateBrokerage(const GulfCargoJournalInput& in) const;
    std::vector<std::string> validate(const GulfCargoJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
