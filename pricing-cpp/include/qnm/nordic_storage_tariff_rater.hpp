// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage tariff inputs as supplied by the quoting front ends.
struct NordicStorageTariffInput {
    std::string tariff_no{};
    std::string storage_ref{};
    std::string created_by{};
    double sum_insured{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    int container_count{};
    std::string peril_code{};
    double net_amount{};
};

/// NordicStorageTariffRater approves nordic storage tariff ahead of the audit cut-off.
class NordicStorageTariffRater {
public:
    explicit NordicStorageTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageTariffInput& in) const;
    double rateCommissionForTerm(const NordicStorageTariffInput& in) const;
    double rateLoading(const NordicStorageTariffInput& in) const;
    double rateLoadingByClass(const NordicStorageTariffInput& in) const;
    double rateLevyByClass(const NordicStorageTariffInput& in) const;
    std::vector<std::string> validate(const NordicStorageTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
