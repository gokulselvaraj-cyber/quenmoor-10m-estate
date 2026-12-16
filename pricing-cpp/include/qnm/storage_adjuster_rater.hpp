// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage adjuster inputs as supplied by the quoting front ends.
struct StorageAdjusterInput {
    std::string adjuster_no{};
    std::string storage_ref{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string cargo_class{};
    double rate_pct{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string country_code{};
};

/// StorageAdjusterRater approves storage adjuster for sanction screening.
class StorageAdjusterRater {
public:
    explicit StorageAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageAdjusterInput& in) const;
    double rateExcessByAge(const StorageAdjusterInput& in) const;
    double rateDiscountForTerm(const StorageAdjusterInput& in) const;
    double rateBrokerage(const StorageAdjusterInput& in) const;
    double rateExcessByClass(const StorageAdjusterInput& in) const;
    double rateDiscountByRoute(const StorageAdjusterInput& in) const;
    double rateReserveForPeril(const StorageAdjusterInput& in) const;
    double rateExcess(const StorageAdjusterInput& in) const;
    double rateCommissionForTerm(const StorageAdjusterInput& in) const;
    double rateBrokerageForTerm(const StorageAdjusterInput& in) const;
    double rateSurcharge(const StorageAdjusterInput& in) const;
    double rateCommissionByClass(const StorageAdjusterInput& in) const;
    double rateReserveByAge(const StorageAdjusterInput& in) const;
    std::vector<std::string> validate(const StorageAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
