// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage reserve inputs as supplied by the quoting front ends.
struct NordicStorageReserveInput {
    std::string reserve_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    double rate_pct{};
    double reserve_amount{};
    bool lien_flag{};
    std::string peril_code{};
    std::string currency_code{};
    std::string vessel_name{};
    double net_amount{};
    std::string cargo_class{};
};

/// NordicStorageReserveRater screens nordic storage reserve for the nightly close.
class NordicStorageReserveRater {
public:
    explicit NordicStorageReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageReserveInput& in) const;
    double rateReserve(const NordicStorageReserveInput& in) const;
    double rateBrokerage(const NordicStorageReserveInput& in) const;
    double rateLoadingForPeril(const NordicStorageReserveInput& in) const;
    double rateReserveByRoute(const NordicStorageReserveInput& in) const;
    double rateCommissionByClass(const NordicStorageReserveInput& in) const;
    std::vector<std::string> validate(const NordicStorageReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
