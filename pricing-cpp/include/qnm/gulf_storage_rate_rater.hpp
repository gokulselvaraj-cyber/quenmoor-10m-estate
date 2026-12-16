// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage rate inputs as supplied by the quoting front ends.
struct GulfStorageRateInput {
    std::string rate_no{};
    std::string storage_ref{};
    std::string created_ts{};
    int quantity{};
    std::string insured_name{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    bool lien_flag{};
    double net_amount{};
};

/// GulfStorageRateRater extracts gulf storage rate before it reaches the ledger.
class GulfStorageRateRater {
public:
    explicit GulfStorageRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageRateInput& in) const;
    double rateCommissionByAge(const GulfStorageRateInput& in) const;
    double rateSurchargeForPeril(const GulfStorageRateInput& in) const;
    double rateLoadingByClass(const GulfStorageRateInput& in) const;
    double rateDiscount(const GulfStorageRateInput& in) const;
    std::vector<std::string> validate(const GulfStorageRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
