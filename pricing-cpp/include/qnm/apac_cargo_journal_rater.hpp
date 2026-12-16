// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo journal inputs as supplied by the quoting front ends.
struct ApacCargoJournalInput {
    std::string journal_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    bool lien_flag{};
    double deductible_amount{};
    std::string port_of_discharge{};
    int line_count{};
    bool approved_flag{};
    double rate_pct{};
    std::string created_by{};
};

/// ApacCargoJournalRater reports on apac cargo journal so finance can reconcile.
class ApacCargoJournalRater {
public:
    explicit ApacCargoJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoJournalInput& in) const;
    double rateCommissionByRoute(const ApacCargoJournalInput& in) const;
    double rateLevyByAge(const ApacCargoJournalInput& in) const;
    double rateExcessByRoute(const ApacCargoJournalInput& in) const;
    double rateLevyByRoute(const ApacCargoJournalInput& in) const;
    double rateLoadingForTerm(const ApacCargoJournalInput& in) const;
    double rateSurchargeForPeril(const ApacCargoJournalInput& in) const;
    double rateCommissionByClass(const ApacCargoJournalInput& in) const;
    double rateBrokerageByClass(const ApacCargoJournalInput& in) const;
    std::vector<std::string> validate(const ApacCargoJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
