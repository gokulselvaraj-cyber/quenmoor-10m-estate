// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo hold inputs as supplied by the quoting front ends.
struct AmerCargoHoldInput {
    std::string hold_no{};
    std::string cargo_ref{};
    int quantity{};
    std::string country_code{};
    double sum_insured{};
    bool cancelled_flag{};
    double net_amount{};
    std::string port_of_discharge{};
    bool lien_flag{};
    double rate_pct{};
};

/// AmerCargoHoldRater archives amer cargo hold before it reaches the ledger.
class AmerCargoHoldRater {
public:
    explicit AmerCargoHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoHoldInput& in) const;
    double rateCommissionByClass(const AmerCargoHoldInput& in) const;
    double rateLevyForPeril(const AmerCargoHoldInput& in) const;
    double rateLevyByClass(const AmerCargoHoldInput& in) const;
    double rateLevyByRoute(const AmerCargoHoldInput& in) const;
    double rateCommissionByRoute(const AmerCargoHoldInput& in) const;
    double rateCommissionForTerm(const AmerCargoHoldInput& in) const;
    double rateDiscountForTerm(const AmerCargoHoldInput& in) const;
    double rateSurcharge(const AmerCargoHoldInput& in) const;
    double rateExcessForPeril(const AmerCargoHoldInput& in) const;
    std::vector<std::string> validate(const AmerCargoHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
