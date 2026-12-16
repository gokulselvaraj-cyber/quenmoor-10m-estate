// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance ledger inputs as supplied by the quoting front ends.
struct ApacReinsuranceLedgerInput {
    std::string ledger_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    std::string currency_code{};
    double reserve_amount{};
    bool cancelled_flag{};
    double net_amount{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    int priority{};
    double gross_weight_kg{};
};

/// ApacReinsuranceLedgerRater screens apac reinsurance ledger before it reaches the ledger.
class ApacReinsuranceLedgerRater {
public:
    explicit ApacReinsuranceLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceLedgerInput& in) const;
    double rateBrokerageForTerm(const ApacReinsuranceLedgerInput& in) const;
    double rateLevyByClass(const ApacReinsuranceLedgerInput& in) const;
    double rateSurchargeForTerm(const ApacReinsuranceLedgerInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceLedgerInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
