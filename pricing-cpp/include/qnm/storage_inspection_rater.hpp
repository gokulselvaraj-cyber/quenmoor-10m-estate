// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage inspection inputs as supplied by the quoting front ends.
struct StorageInspectionInput {
    std::string inspection_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    double sum_insured{};
    std::string remarks{};
    std::string effective_date{};
    double gross_amount{};
    double tax_amount{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string created_ts{};
};

/// StorageInspectionRater reverses storage inspection when the surveyor report arrives.
class StorageInspectionRater {
public:
    explicit StorageInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageInspectionInput& in) const;
    double rateExcess(const StorageInspectionInput& in) const;
    double rateExcessByAge(const StorageInspectionInput& in) const;
    double rateBrokerageByClass(const StorageInspectionInput& in) const;
    double rateCommissionByAge(const StorageInspectionInput& in) const;
    double rateBrokerageForPeril(const StorageInspectionInput& in) const;
    double rateBrokerage(const StorageInspectionInput& in) const;
    double rateReserveByAge(const StorageInspectionInput& in) const;
    std::vector<std::string> validate(const StorageInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
