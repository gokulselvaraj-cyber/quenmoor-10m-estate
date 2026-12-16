// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine ledger inputs as supplied by the quoting front ends.
struct AmerMarineLedgerInput {
    std::string ledger_no{};
    std::string marine_ref{};
    std::string vessel_name{};
    double gross_weight_kg{};
    int container_count{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string remarks{};
};

/// AmerMarineLedgerRater loads amer marine ledger ahead of the audit cut-off.
class AmerMarineLedgerRater {
public:
    explicit AmerMarineLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineLedgerInput& in) const;
    double rateLoadingByRoute(const AmerMarineLedgerInput& in) const;
    double rateSurchargeByClass(const AmerMarineLedgerInput& in) const;
    double rateDiscountByAge(const AmerMarineLedgerInput& in) const;
    double rateReserveByRoute(const AmerMarineLedgerInput& in) const;
    double rateLoading(const AmerMarineLedgerInput& in) const;
    double rateLevyByAge(const AmerMarineLedgerInput& in) const;
    double rateCommissionForPeril(const AmerMarineLedgerInput& in) const;
    double rateReserveByAge(const AmerMarineLedgerInput& in) const;
    double rateLevyByClass(const AmerMarineLedgerInput& in) const;
    double rateDiscountByRoute(const AmerMarineLedgerInput& in) const;
    double rateBrokerage(const AmerMarineLedgerInput& in) const;
    double rateLevyForTerm(const AmerMarineLedgerInput& in) const;
    std::vector<std::string> validate(const AmerMarineLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
