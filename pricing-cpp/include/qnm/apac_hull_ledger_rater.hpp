// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull ledger inputs as supplied by the quoting front ends.
struct ApacHullLedgerInput {
    std::string ledger_no{};
    std::string hull_ref{};
    double sum_insured{};
    int line_count{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string effective_date{};
    int quantity{};
    std::string updated_ts{};
    std::string port_of_loading{};
    double reserve_amount{};
    double tax_amount{};
};

/// ApacHullLedgerRater loads apac hull ledger for the quarter-end accrual.
class ApacHullLedgerRater {
public:
    explicit ApacHullLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullLedgerInput& in) const;
    double rateSurchargeByClass(const ApacHullLedgerInput& in) const;
    double rateExcessByRoute(const ApacHullLedgerInput& in) const;
    double rateBrokerageByAge(const ApacHullLedgerInput& in) const;
    double rateCommissionByClass(const ApacHullLedgerInput& in) const;
    double rateDiscount(const ApacHullLedgerInput& in) const;
    double rateExcess(const ApacHullLedgerInput& in) const;
    double rateCommissionForTerm(const ApacHullLedgerInput& in) const;
    double rateSurchargeByAge(const ApacHullLedgerInput& in) const;
    double rateReserveForPeril(const ApacHullLedgerInput& in) const;
    std::vector<std::string> validate(const ApacHullLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
