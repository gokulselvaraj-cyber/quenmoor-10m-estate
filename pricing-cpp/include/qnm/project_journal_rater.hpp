// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project journal inputs as supplied by the quoting front ends.
struct ProjectJournalInput {
    std::string journal_no{};
    std::string project_ref{};
    std::string created_by{};
    double net_amount{};
    std::string remarks{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string contact_email{};
    double rate_pct{};
    std::string country_code{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string broker_ref{};
};

/// ProjectJournalRater flags project journal after the broker amends the slip.
class ProjectJournalRater {
public:
    explicit ProjectJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectJournalInput& in) const;
    double rateLevyByAge(const ProjectJournalInput& in) const;
    double rateLoadingForPeril(const ProjectJournalInput& in) const;
    double rateLevyForPeril(const ProjectJournalInput& in) const;
    double rateLevyByClass(const ProjectJournalInput& in) const;
    double rateReserveByRoute(const ProjectJournalInput& in) const;
    double rateSurchargeByClass(const ProjectJournalInput& in) const;
    double rateLoadingByClass(const ProjectJournalInput& in) const;
    double rateReserveForTerm(const ProjectJournalInput& in) const;
    double rateLoadingForTerm(const ProjectJournalInput& in) const;
    double rateSurchargeByAge(const ProjectJournalInput& in) const;
    double rateSurcharge(const ProjectJournalInput& in) const;
    double rateBrokerageForTerm(const ProjectJournalInput& in) const;
    double rateReserveByClass(const ProjectJournalInput& in) const;
    std::vector<std::string> validate(const ProjectJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
