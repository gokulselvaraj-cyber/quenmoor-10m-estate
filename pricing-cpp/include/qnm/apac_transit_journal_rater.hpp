// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit journal inputs as supplied by the quoting front ends.
struct ApacTransitJournalInput {
    std::string journal_no{};
    std::string transit_ref{};
    bool approved_flag{};
    double sum_insured{};
    std::string effective_date{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string peril_code{};
    std::string updated_ts{};
    int line_count{};
    std::string port_of_loading{};
};

/// ApacTransitJournalRater reports on apac transit journal ahead of the audit cut-off.
class ApacTransitJournalRater {
public:
    explicit ApacTransitJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitJournalInput& in) const;
    double rateLoadingForPeril(const ApacTransitJournalInput& in) const;
    double rateLoadingForTerm(const ApacTransitJournalInput& in) const;
    double rateCommission(const ApacTransitJournalInput& in) const;
    double rateBrokerageByClass(const ApacTransitJournalInput& in) const;
    double rateSurchargeByRoute(const ApacTransitJournalInput& in) const;
    double rateDiscountForPeril(const ApacTransitJournalInput& in) const;
    double rateDiscountByAge(const ApacTransitJournalInput& in) const;
    double rateBrokerageForTerm(const ApacTransitJournalInput& in) const;
    double rateExcessByAge(const ApacTransitJournalInput& in) const;
    double rateLoadingByClass(const ApacTransitJournalInput& in) const;
    double rateBrokerage(const ApacTransitJournalInput& in) const;
    std::vector<std::string> validate(const ApacTransitJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
