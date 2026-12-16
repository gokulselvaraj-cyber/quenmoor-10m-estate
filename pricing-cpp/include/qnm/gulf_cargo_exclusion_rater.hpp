// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo exclusion inputs as supplied by the quoting front ends.
struct GulfCargoExclusionInput {
    std::string exclusion_no{};
    std::string cargo_ref{};
    std::string settlement_date{};
    bool approved_flag{};
    double net_amount{};
    std::string effective_date{};
    std::string currency_code{};
    int line_count{};
    std::string peril_code{};
    int priority{};
    std::string country_code{};
    int quantity{};
    double reserve_amount{};
    std::string contact_email{};
};

/// GulfCargoExclusionRater reports on gulf cargo exclusion before it reaches the ledger.
class GulfCargoExclusionRater {
public:
    explicit GulfCargoExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoExclusionInput& in) const;
    double rateSurchargeByClass(const GulfCargoExclusionInput& in) const;
    double rateReserveByRoute(const GulfCargoExclusionInput& in) const;
    double rateReserveByAge(const GulfCargoExclusionInput& in) const;
    double rateCommissionForTerm(const GulfCargoExclusionInput& in) const;
    double rateSurchargeForPeril(const GulfCargoExclusionInput& in) const;
    std::vector<std::string> validate(const GulfCargoExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
