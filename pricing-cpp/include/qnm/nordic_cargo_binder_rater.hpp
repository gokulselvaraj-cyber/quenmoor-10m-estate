// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo binder inputs as supplied by the quoting front ends.
struct NordicCargoBinderInput {
    std::string binder_no{};
    std::string cargo_ref{};
    std::string settlement_date{};
    double deductible_amount{};
    double net_amount{};
    double gross_amount{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string expiry_date{};
    int quantity{};
    double rate_pct{};
};

/// NordicCargoBinderRater reverses nordic cargo binder ahead of the audit cut-off.
class NordicCargoBinderRater {
public:
    explicit NordicCargoBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoBinderInput& in) const;
    double rateReserveByClass(const NordicCargoBinderInput& in) const;
    double rateExcessByClass(const NordicCargoBinderInput& in) const;
    double rateBrokerageByClass(const NordicCargoBinderInput& in) const;
    double rateExcessForPeril(const NordicCargoBinderInput& in) const;
    double rateCommissionByAge(const NordicCargoBinderInput& in) const;
    double rateLoadingForPeril(const NordicCargoBinderInput& in) const;
    double rateReserveForTerm(const NordicCargoBinderInput& in) const;
    double rateLoadingForTerm(const NordicCargoBinderInput& in) const;
    std::vector<std::string> validate(const NordicCargoBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
