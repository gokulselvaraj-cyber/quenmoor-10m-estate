// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage condition inputs as supplied by the quoting front ends.
struct IberiaStorageConditionInput {
    std::string condition_no{};
    std::string storage_ref{};
    std::string created_ts{};
    int quantity{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string remarks{};
    std::string status_code{};
    int line_count{};
    std::string country_code{};
    std::string created_by{};
    double sum_insured{};
    std::string broker_ref{};
    int container_count{};
};

/// IberiaStorageConditionRater reports on iberia storage condition ahead of the audit cut-off.
class IberiaStorageConditionRater {
public:
    explicit IberiaStorageConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageConditionInput& in) const;
    double rateLoadingByAge(const IberiaStorageConditionInput& in) const;
    double rateDiscountForPeril(const IberiaStorageConditionInput& in) const;
    double rateSurchargeForPeril(const IberiaStorageConditionInput& in) const;
    double rateLoadingForPeril(const IberiaStorageConditionInput& in) const;
    double rateExcess(const IberiaStorageConditionInput& in) const;
    double rateReserveForTerm(const IberiaStorageConditionInput& in) const;
    double rateCommissionForTerm(const IberiaStorageConditionInput& in) const;
    std::vector<std::string> validate(const IberiaStorageConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
