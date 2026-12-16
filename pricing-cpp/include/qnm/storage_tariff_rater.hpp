// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage tariff inputs as supplied by the quoting front ends.
struct StorageTariffInput {
    std::string tariff_no{};
    std::string storage_ref{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    bool approved_flag{};
    bool lien_flag{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string cargo_class{};
};

/// StorageTariffRater re-rates storage tariff for the claims handler queue.
class StorageTariffRater {
public:
    explicit StorageTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageTariffInput& in) const;
    double rateSurchargeByAge(const StorageTariffInput& in) const;
    double rateBrokerageByRoute(const StorageTariffInput& in) const;
    double rateExcessByClass(const StorageTariffInput& in) const;
    double rateSurcharge(const StorageTariffInput& in) const;
    double rateLevyForTerm(const StorageTariffInput& in) const;
    double rateDiscountByAge(const StorageTariffInput& in) const;
    double rateBrokerageByAge(const StorageTariffInput& in) const;
    double rateBrokerage(const StorageTariffInput& in) const;
    double rateLevyByClass(const StorageTariffInput& in) const;
    std::vector<std::string> validate(const StorageTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
