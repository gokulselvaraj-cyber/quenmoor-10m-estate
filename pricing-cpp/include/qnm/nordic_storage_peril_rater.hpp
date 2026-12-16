// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage peril inputs as supplied by the quoting front ends.
struct NordicStoragePerilInput {
    std::string peril_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    std::string remarks{};
    double rate_pct{};
    bool lien_flag{};
    std::string cargo_class{};
    double gross_amount{};
    int priority{};
};

/// NordicStoragePerilRater posts nordic storage peril before it reaches the ledger.
class NordicStoragePerilRater {
public:
    explicit NordicStoragePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStoragePerilInput& in) const;
    double rateLoadingForPeril(const NordicStoragePerilInput& in) const;
    double rateReserve(const NordicStoragePerilInput& in) const;
    double rateCommission(const NordicStoragePerilInput& in) const;
    double rateReserveForTerm(const NordicStoragePerilInput& in) const;
    double rateDiscountByClass(const NordicStoragePerilInput& in) const;
    double rateBrokerage(const NordicStoragePerilInput& in) const;
    double rateSurchargeByAge(const NordicStoragePerilInput& in) const;
    double rateSurchargeByRoute(const NordicStoragePerilInput& in) const;
    double rateBrokerageForTerm(const NordicStoragePerilInput& in) const;
    double rateLevyByRoute(const NordicStoragePerilInput& in) const;
    std::vector<std::string> validate(const NordicStoragePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
