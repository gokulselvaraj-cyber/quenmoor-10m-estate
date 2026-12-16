// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland ledger inputs as supplied by the quoting front ends.
struct ApacInlandLedgerInput {
    std::string ledger_no{};
    std::string inland_ref{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string cargo_class{};
    std::string contact_email{};
    double net_amount{};
    int priority{};
    double deductible_amount{};
    int container_count{};
    std::string peril_code{};
    double rate_pct{};
};

/// ApacInlandLedgerRater posts apac inland ledger for the nightly close.
class ApacInlandLedgerRater {
public:
    explicit ApacInlandLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandLedgerInput& in) const;
    double rateBrokerageForPeril(const ApacInlandLedgerInput& in) const;
    double rateDiscountByRoute(const ApacInlandLedgerInput& in) const;
    double rateCommission(const ApacInlandLedgerInput& in) const;
    double rateLevyByClass(const ApacInlandLedgerInput& in) const;
    double rateCommissionForTerm(const ApacInlandLedgerInput& in) const;
    double rateSurchargeForTerm(const ApacInlandLedgerInput& in) const;
    double rateBrokerageByRoute(const ApacInlandLedgerInput& in) const;
    double rateLoadingByRoute(const ApacInlandLedgerInput& in) const;
    double rateLevyForPeril(const ApacInlandLedgerInput& in) const;
    std::vector<std::string> validate(const ApacInlandLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
