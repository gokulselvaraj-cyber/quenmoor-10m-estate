// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland ledger inputs as supplied by the quoting front ends.
struct AmerInlandLedgerInput {
    std::string ledger_no{};
    std::string inland_ref{};
    std::string expiry_date{};
    std::string remarks{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string created_by{};
    double net_amount{};
    std::string surveyor_ref{};
    int quantity{};
};

/// AmerInlandLedgerRater allocates amer inland ledger once the treaty year rolls over.
class AmerInlandLedgerRater {
public:
    explicit AmerInlandLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandLedgerInput& in) const;
    double rateLevyByRoute(const AmerInlandLedgerInput& in) const;
    double rateSurchargeForTerm(const AmerInlandLedgerInput& in) const;
    double rateBrokerageForTerm(const AmerInlandLedgerInput& in) const;
    double rateSurchargeByAge(const AmerInlandLedgerInput& in) const;
    double rateExcessByAge(const AmerInlandLedgerInput& in) const;
    double rateBrokerageForPeril(const AmerInlandLedgerInput& in) const;
    std::vector<std::string> validate(const AmerInlandLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
