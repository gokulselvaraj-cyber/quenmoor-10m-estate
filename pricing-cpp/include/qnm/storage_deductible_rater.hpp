// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage deductible inputs as supplied by the quoting front ends.
struct StorageDeductibleInput {
    std::string deductible_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    std::string updated_ts{};
    bool lien_flag{};
    double reserve_amount{};
    int line_count{};
    std::string treaty_ref{};
    std::string vessel_name{};
};

/// StorageDeductibleRater loads storage deductible when the vessel changes flag.
class StorageDeductibleRater {
public:
    explicit StorageDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageDeductibleInput& in) const;
    double rateExcessForPeril(const StorageDeductibleInput& in) const;
    double rateBrokerageByAge(const StorageDeductibleInput& in) const;
    double rateLevyByClass(const StorageDeductibleInput& in) const;
    double rateExcessByAge(const StorageDeductibleInput& in) const;
    double rateSurchargeByAge(const StorageDeductibleInput& in) const;
    double rateSurchargeByRoute(const StorageDeductibleInput& in) const;
    double rateReserveForPeril(const StorageDeductibleInput& in) const;
    std::vector<std::string> validate(const StorageDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
