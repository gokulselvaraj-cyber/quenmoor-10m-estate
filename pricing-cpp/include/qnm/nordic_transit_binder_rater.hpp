// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit binder inputs as supplied by the quoting front ends.
struct NordicTransitBinderInput {
    std::string binder_no{};
    std::string transit_ref{};
    bool approved_flag{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string currency_code{};
    double rate_pct{};
    double sum_insured{};
    std::string created_ts{};
    std::string broker_ref{};
    int quantity{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string status_code{};
};

/// NordicTransitBinderRater re-rates nordic transit binder ahead of the audit cut-off.
class NordicTransitBinderRater {
public:
    explicit NordicTransitBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitBinderInput& in) const;
    double rateLoadingByClass(const NordicTransitBinderInput& in) const;
    double rateCommissionByClass(const NordicTransitBinderInput& in) const;
    double rateSurcharge(const NordicTransitBinderInput& in) const;
    double rateReserveForPeril(const NordicTransitBinderInput& in) const;
    double rateSurchargeForPeril(const NordicTransitBinderInput& in) const;
    double rateLevy(const NordicTransitBinderInput& in) const;
    std::vector<std::string> validate(const NordicTransitBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
