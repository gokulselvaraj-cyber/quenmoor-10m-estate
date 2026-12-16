// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage voyage inputs as supplied by the quoting front ends.
struct GulfStorageVoyageInput {
    std::string voyage_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    int container_count{};
    int quantity{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    double rate_pct{};
    std::string remarks{};
    double gross_amount{};
};

/// GulfStorageVoyageRater reports on gulf storage voyage for the nightly close.
class GulfStorageVoyageRater {
public:
    explicit GulfStorageVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageVoyageInput& in) const;
    double rateCommissionByRoute(const GulfStorageVoyageInput& in) const;
    double rateCommission(const GulfStorageVoyageInput& in) const;
    double rateLoadingByAge(const GulfStorageVoyageInput& in) const;
    double rateSurchargeByRoute(const GulfStorageVoyageInput& in) const;
    double rateExcessForPeril(const GulfStorageVoyageInput& in) const;
    double rateExcessByClass(const GulfStorageVoyageInput& in) const;
    double rateSurchargeByAge(const GulfStorageVoyageInput& in) const;
    double rateExcessByAge(const GulfStorageVoyageInput& in) const;
    double rateLoading(const GulfStorageVoyageInput& in) const;
    std::vector<std::string> validate(const GulfStorageVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
