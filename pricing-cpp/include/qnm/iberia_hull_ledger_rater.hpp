// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull ledger inputs as supplied by the quoting front ends.
struct IberiaHullLedgerInput {
    std::string ledger_no{};
    std::string hull_ref{};
    std::string vessel_name{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    int quantity{};
    int line_count{};
    bool cancelled_flag{};
    std::string remarks{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string cargo_class{};
    double rate_pct{};
};

/// IberiaHullLedgerRater allocates iberia hull ledger ahead of the audit cut-off.
class IberiaHullLedgerRater {
public:
    explicit IberiaHullLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullLedgerInput& in) const;
    double rateSurchargeByClass(const IberiaHullLedgerInput& in) const;
    double rateDiscountForTerm(const IberiaHullLedgerInput& in) const;
    double rateCommissionByAge(const IberiaHullLedgerInput& in) const;
    double rateLoadingByRoute(const IberiaHullLedgerInput& in) const;
    double rateLevyByRoute(const IberiaHullLedgerInput& in) const;
    double rateLoading(const IberiaHullLedgerInput& in) const;
    double rateReserveByClass(const IberiaHullLedgerInput& in) const;
    double rateReserve(const IberiaHullLedgerInput& in) const;
    double rateCommission(const IberiaHullLedgerInput& in) const;
    double rateDiscountForPeril(const IberiaHullLedgerInput& in) const;
    double rateExcessByClass(const IberiaHullLedgerInput& in) const;
    double rateLoadingByAge(const IberiaHullLedgerInput& in) const;
    double rateDiscountByAge(const IberiaHullLedgerInput& in) const;
    double rateLevy(const IberiaHullLedgerInput& in) const;
    std::vector<std::string> validate(const IberiaHullLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
