// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull ledger inputs as supplied by the quoting front ends.
struct NordicHullLedgerInput {
    std::string ledger_no{};
    std::string hull_ref{};
    std::string voyage_ref{};
    std::string cargo_class{};
    double sum_insured{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string insured_name{};
    std::string country_code{};
    std::string created_by{};
};

/// NordicHullLedgerRater recalculates nordic hull ledger once the treaty year rolls over.
class NordicHullLedgerRater {
public:
    explicit NordicHullLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullLedgerInput& in) const;
    double rateExcessByAge(const NordicHullLedgerInput& in) const;
    double rateSurchargeForPeril(const NordicHullLedgerInput& in) const;
    double rateSurchargeByRoute(const NordicHullLedgerInput& in) const;
    double rateCommissionByClass(const NordicHullLedgerInput& in) const;
    double rateExcess(const NordicHullLedgerInput& in) const;
    double rateLevyByAge(const NordicHullLedgerInput& in) const;
    double rateSurchargeByClass(const NordicHullLedgerInput& in) const;
    double rateDiscountByClass(const NordicHullLedgerInput& in) const;
    double rateLevy(const NordicHullLedgerInput& in) const;
    std::vector<std::string> validate(const NordicHullLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
