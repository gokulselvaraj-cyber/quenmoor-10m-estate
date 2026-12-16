// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland ledger inputs as supplied by the quoting front ends.
struct NordicInlandLedgerInput {
    std::string ledger_no{};
    std::string inland_ref{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string vessel_name{};
    int container_count{};
    std::string effective_date{};
    bool approved_flag{};
};

/// NordicInlandLedgerRater approves nordic inland ledger when the surveyor report arrives.
class NordicInlandLedgerRater {
public:
    explicit NordicInlandLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandLedgerInput& in) const;
    double rateLoadingByClass(const NordicInlandLedgerInput& in) const;
    double rateCommissionForPeril(const NordicInlandLedgerInput& in) const;
    double rateReserveForPeril(const NordicInlandLedgerInput& in) const;
    double rateCommission(const NordicInlandLedgerInput& in) const;
    double rateDiscountForPeril(const NordicInlandLedgerInput& in) const;
    double rateBrokerageForPeril(const NordicInlandLedgerInput& in) const;
    double rateDiscountForTerm(const NordicInlandLedgerInput& in) const;
    double rateLoadingForTerm(const NordicInlandLedgerInput& in) const;
    double rateLevyForTerm(const NordicInlandLedgerInput& in) const;
    double rateBrokerageByClass(const NordicInlandLedgerInput& in) const;
    double rateBrokerageByAge(const NordicInlandLedgerInput& in) const;
    double rateSurchargeByClass(const NordicInlandLedgerInput& in) const;
    std::vector<std::string> validate(const NordicInlandLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
