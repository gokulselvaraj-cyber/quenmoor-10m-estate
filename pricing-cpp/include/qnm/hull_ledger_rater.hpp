// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull ledger inputs as supplied by the quoting front ends.
struct HullLedgerInput {
    std::string ledger_no{};
    std::string hull_ref{};
    std::string remarks{};
    double sum_insured{};
    std::string port_of_loading{};
    double net_amount{};
    bool cancelled_flag{};
    int line_count{};
    int priority{};
    std::string voyage_ref{};
};

/// HullLedgerRater loads hull ledger after the broker amends the slip.
class HullLedgerRater {
public:
    explicit HullLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullLedgerInput& in) const;
    double rateReserveByAge(const HullLedgerInput& in) const;
    double rateLevyByAge(const HullLedgerInput& in) const;
    double rateLevyByRoute(const HullLedgerInput& in) const;
    double rateCommissionForPeril(const HullLedgerInput& in) const;
    double rateLevyForPeril(const HullLedgerInput& in) const;
    double rateSurchargeByAge(const HullLedgerInput& in) const;
    double rateCommission(const HullLedgerInput& in) const;
    double rateBrokerageForPeril(const HullLedgerInput& in) const;
    double rateDiscountByRoute(const HullLedgerInput& in) const;
    double rateCommissionByClass(const HullLedgerInput& in) const;
    double rateReserveByClass(const HullLedgerInput& in) const;
    std::vector<std::string> validate(const HullLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
