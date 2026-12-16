// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull ledger inputs as supplied by the quoting front ends.
struct AmerHullLedgerInput {
    std::string ledger_no{};
    std::string hull_ref{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string remarks{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string updated_ts{};
    double exposure_amount{};
};

/// AmerHullLedgerRater reconciles amer hull ledger ahead of the audit cut-off.
class AmerHullLedgerRater {
public:
    explicit AmerHullLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullLedgerInput& in) const;
    double rateDiscountByAge(const AmerHullLedgerInput& in) const;
    double rateLevyByRoute(const AmerHullLedgerInput& in) const;
    double rateLoadingByRoute(const AmerHullLedgerInput& in) const;
    double rateExcessByClass(const AmerHullLedgerInput& in) const;
    std::vector<std::string> validate(const AmerHullLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
