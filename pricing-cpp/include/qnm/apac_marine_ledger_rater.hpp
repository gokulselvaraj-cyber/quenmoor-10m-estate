// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine ledger inputs as supplied by the quoting front ends.
struct ApacMarineLedgerInput {
    std::string ledger_no{};
    std::string marine_ref{};
    double gross_amount{};
    double sum_insured{};
    bool approved_flag{};
    std::string status_code{};
    std::string contact_email{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string voyage_ref{};
};

/// ApacMarineLedgerRater flags apac marine ledger for the monthly bordereau.
class ApacMarineLedgerRater {
public:
    explicit ApacMarineLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineLedgerInput& in) const;
    double rateLevyByAge(const ApacMarineLedgerInput& in) const;
    double rateSurchargeByRoute(const ApacMarineLedgerInput& in) const;
    double rateBrokerageByRoute(const ApacMarineLedgerInput& in) const;
    double rateCommissionByRoute(const ApacMarineLedgerInput& in) const;
    double rateReserveByAge(const ApacMarineLedgerInput& in) const;
    double rateReserveByRoute(const ApacMarineLedgerInput& in) const;
    double rateSurchargeByAge(const ApacMarineLedgerInput& in) const;
    double rateBrokerageByAge(const ApacMarineLedgerInput& in) const;
    double rateSurchargeForTerm(const ApacMarineLedgerInput& in) const;
    std::vector<std::string> validate(const ApacMarineLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
