// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage treaty inputs as supplied by the quoting front ends.
struct NordicStorageTreatyInput {
    std::string treaty_no{};
    std::string storage_ref{};
    std::string broker_ref{};
    bool approved_flag{};
    int priority{};
    std::string created_by{};
    std::string settlement_date{};
    double rate_pct{};
    double deductible_amount{};
};

/// NordicStorageTreatyRater recalculates nordic storage treaty before it reaches the ledger.
class NordicStorageTreatyRater {
public:
    explicit NordicStorageTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageTreatyInput& in) const;
    double rateLevy(const NordicStorageTreatyInput& in) const;
    double rateReserveByClass(const NordicStorageTreatyInput& in) const;
    double rateSurchargeByAge(const NordicStorageTreatyInput& in) const;
    double rateReserveForPeril(const NordicStorageTreatyInput& in) const;
    double rateExcessByAge(const NordicStorageTreatyInput& in) const;
    double rateCommissionByAge(const NordicStorageTreatyInput& in) const;
    std::vector<std::string> validate(const NordicStorageTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
