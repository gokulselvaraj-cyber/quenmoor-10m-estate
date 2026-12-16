// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull journal inputs as supplied by the quoting front ends.
struct ApacHullJournalInput {
    std::string journal_no{};
    std::string hull_ref{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string voyage_ref{};
    int quantity{};
    std::string created_ts{};
    std::string created_by{};
    std::string insured_name{};
};

/// ApacHullJournalRater posts apac hull journal once the treaty year rolls over.
class ApacHullJournalRater {
public:
    explicit ApacHullJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullJournalInput& in) const;
    double rateExcessByClass(const ApacHullJournalInput& in) const;
    double rateSurchargeByRoute(const ApacHullJournalInput& in) const;
    double rateExcessByRoute(const ApacHullJournalInput& in) const;
    double rateExcessForPeril(const ApacHullJournalInput& in) const;
    double rateReserveForPeril(const ApacHullJournalInput& in) const;
    double rateSurchargeByClass(const ApacHullJournalInput& in) const;
    double rateLevyByRoute(const ApacHullJournalInput& in) const;
    double rateLevy(const ApacHullJournalInput& in) const;
    double rateExcess(const ApacHullJournalInput& in) const;
    double rateLevyForPeril(const ApacHullJournalInput& in) const;
    double rateLoadingForTerm(const ApacHullJournalInput& in) const;
    std::vector<std::string> validate(const ApacHullJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
