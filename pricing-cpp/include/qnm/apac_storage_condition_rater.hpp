// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage condition inputs as supplied by the quoting front ends.
struct ApacStorageConditionInput {
    std::string condition_no{};
    std::string storage_ref{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string broker_ref{};
    bool lien_flag{};
    int container_count{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string insured_name{};
    std::string remarks{};
    std::string created_ts{};
};

/// ApacStorageConditionRater reports on apac storage condition when the vessel changes flag.
class ApacStorageConditionRater {
public:
    explicit ApacStorageConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageConditionInput& in) const;
    double rateLevyForPeril(const ApacStorageConditionInput& in) const;
    double rateLoadingByAge(const ApacStorageConditionInput& in) const;
    double rateSurchargeByClass(const ApacStorageConditionInput& in) const;
    double rateReserveByAge(const ApacStorageConditionInput& in) const;
    double rateBrokerageForPeril(const ApacStorageConditionInput& in) const;
    double rateCommissionForTerm(const ApacStorageConditionInput& in) const;
    double rateLoadingForPeril(const ApacStorageConditionInput& in) const;
    double rateBrokerageByAge(const ApacStorageConditionInput& in) const;
    double rateReserveByRoute(const ApacStorageConditionInput& in) const;
    std::vector<std::string> validate(const ApacStorageConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
