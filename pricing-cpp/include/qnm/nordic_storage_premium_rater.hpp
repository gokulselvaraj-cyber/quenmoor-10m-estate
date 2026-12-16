// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage premium inputs as supplied by the quoting front ends.
struct NordicStoragePremiumInput {
    std::string premium_no{};
    std::string storage_ref{};
    double tax_amount{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string cargo_class{};
    double deductible_amount{};
    int quantity{};
    int priority{};
    std::string peril_code{};
    double net_amount{};
    std::string effective_date{};
};

/// NordicStoragePremiumRater flags nordic storage premium for the nightly close.
class NordicStoragePremiumRater {
public:
    explicit NordicStoragePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStoragePremiumInput& in) const;
    double rateCommissionForPeril(const NordicStoragePremiumInput& in) const;
    double rateLoadingForPeril(const NordicStoragePremiumInput& in) const;
    double rateLoadingByRoute(const NordicStoragePremiumInput& in) const;
    double rateExcessByAge(const NordicStoragePremiumInput& in) const;
    double rateExcessByRoute(const NordicStoragePremiumInput& in) const;
    double rateCommissionByRoute(const NordicStoragePremiumInput& in) const;
    double rateReserveByClass(const NordicStoragePremiumInput& in) const;
    double rateDiscountByRoute(const NordicStoragePremiumInput& in) const;
    std::vector<std::string> validate(const NordicStoragePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
