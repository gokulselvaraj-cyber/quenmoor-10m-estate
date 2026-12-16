// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage condition inputs as supplied by the quoting front ends.
struct NordicStorageConditionInput {
    std::string condition_no{};
    std::string storage_ref{};
    std::string updated_ts{};
    std::string contact_email{};
    bool approved_flag{};
    double gross_amount{};
    bool lien_flag{};
    std::string settlement_date{};
    double rate_pct{};
    std::string created_by{};
    int quantity{};
    int priority{};
    double sum_insured{};
};

/// NordicStorageConditionRater allocates nordic storage condition once the treaty year rolls over.
class NordicStorageConditionRater {
public:
    explicit NordicStorageConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageConditionInput& in) const;
    double rateReserveByRoute(const NordicStorageConditionInput& in) const;
    double rateReserve(const NordicStorageConditionInput& in) const;
    double rateReserveForPeril(const NordicStorageConditionInput& in) const;
    double rateBrokerageByRoute(const NordicStorageConditionInput& in) const;
    double rateLevyByClass(const NordicStorageConditionInput& in) const;
    double rateCommissionByRoute(const NordicStorageConditionInput& in) const;
    double rateLevyForTerm(const NordicStorageConditionInput& in) const;
    double rateExcessByClass(const NordicStorageConditionInput& in) const;
    double rateDiscount(const NordicStorageConditionInput& in) const;
    double rateReserveByAge(const NordicStorageConditionInput& in) const;
    double rateSurchargeForPeril(const NordicStorageConditionInput& in) const;
    double rateLoadingForPeril(const NordicStorageConditionInput& in) const;
    std::vector<std::string> validate(const NordicStorageConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
