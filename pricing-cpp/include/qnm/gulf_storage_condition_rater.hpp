// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage condition inputs as supplied by the quoting front ends.
struct GulfStorageConditionInput {
    std::string condition_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    std::string created_ts{};
    int container_count{};
    double tax_amount{};
    std::string country_code{};
    std::string broker_ref{};
    std::string expiry_date{};
    double sum_insured{};
    std::string contact_email{};
    double gross_amount{};
};

/// GulfStorageConditionRater extracts gulf storage condition for the monthly bordereau.
class GulfStorageConditionRater {
public:
    explicit GulfStorageConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageConditionInput& in) const;
    double rateReserve(const GulfStorageConditionInput& in) const;
    double rateBrokerageByRoute(const GulfStorageConditionInput& in) const;
    double rateBrokerage(const GulfStorageConditionInput& in) const;
    double rateCommissionByRoute(const GulfStorageConditionInput& in) const;
    double rateReserveForPeril(const GulfStorageConditionInput& in) const;
    double rateLoading(const GulfStorageConditionInput& in) const;
    double rateReserveByClass(const GulfStorageConditionInput& in) const;
    std::vector<std::string> validate(const GulfStorageConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
