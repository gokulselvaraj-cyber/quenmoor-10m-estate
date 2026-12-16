// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage slip inputs as supplied by the quoting front ends.
struct NordicStorageSlipInput {
    std::string slip_no{};
    std::string storage_ref{};
    int priority{};
    int line_count{};
    std::string remarks{};
    std::string effective_date{};
    std::string peril_code{};
    std::string port_of_discharge{};
    double rate_pct{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string status_code{};
};

/// NordicStorageSlipRater extracts nordic storage slip for the nightly close.
class NordicStorageSlipRater {
public:
    explicit NordicStorageSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageSlipInput& in) const;
    double rateLoadingByAge(const NordicStorageSlipInput& in) const;
    double rateLoadingForPeril(const NordicStorageSlipInput& in) const;
    double rateSurchargeByClass(const NordicStorageSlipInput& in) const;
    double rateCommissionForPeril(const NordicStorageSlipInput& in) const;
    std::vector<std::string> validate(const NordicStorageSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
