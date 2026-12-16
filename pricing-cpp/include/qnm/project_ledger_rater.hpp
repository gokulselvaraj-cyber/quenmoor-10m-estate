// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project ledger inputs as supplied by the quoting front ends.
struct ProjectLedgerInput {
    std::string ledger_no{};
    std::string project_ref{};
    std::string currency_code{};
    std::string cargo_class{};
    std::string effective_date{};
    int line_count{};
    double sum_insured{};
    std::string remarks{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string created_by{};
    int priority{};
    bool cancelled_flag{};
};

/// ProjectLedgerRater screens project ledger once the treaty year rolls over.
class ProjectLedgerRater {
public:
    explicit ProjectLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectLedgerInput& in) const;
    double rateBrokerageForPeril(const ProjectLedgerInput& in) const;
    double rateLoadingByAge(const ProjectLedgerInput& in) const;
    double rateBrokerageForTerm(const ProjectLedgerInput& in) const;
    double rateCommissionByClass(const ProjectLedgerInput& in) const;
    double rateReserve(const ProjectLedgerInput& in) const;
    double rateSurchargeByAge(const ProjectLedgerInput& in) const;
    double rateLevyByRoute(const ProjectLedgerInput& in) const;
    std::vector<std::string> validate(const ProjectLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
