// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage cession inputs as supplied by the quoting front ends.
struct NordicStorageCessionInput {
    std::string cession_no{};
    std::string storage_ref{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string cargo_class{};
    double rate_pct{};
    double deductible_amount{};
    std::string treaty_ref{};
    double net_amount{};
    std::string expiry_date{};
    std::string broker_ref{};
    double tax_amount{};
    int quantity{};
    std::string created_by{};
};

/// NordicStorageCessionRater posts nordic storage cession for the nightly close.
class NordicStorageCessionRater {
public:
    explicit NordicStorageCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageCessionInput& in) const;
    double rateDiscountForPeril(const NordicStorageCessionInput& in) const;
    double rateExcessByClass(const NordicStorageCessionInput& in) const;
    double rateDiscountByRoute(const NordicStorageCessionInput& in) const;
    double rateLoadingForPeril(const NordicStorageCessionInput& in) const;
    double rateLevyForTerm(const NordicStorageCessionInput& in) const;
    double rateCommissionByRoute(const NordicStorageCessionInput& in) const;
    double rateCommission(const NordicStorageCessionInput& in) const;
    double rateSurchargeByAge(const NordicStorageCessionInput& in) const;
    double rateSurchargeForPeril(const NordicStorageCessionInput& in) const;
    double rateCommissionByAge(const NordicStorageCessionInput& in) const;
    double rateReserveByClass(const NordicStorageCessionInput& in) const;
    std::vector<std::string> validate(const NordicStorageCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
