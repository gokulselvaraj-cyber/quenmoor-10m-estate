// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project binder inputs as supplied by the quoting front ends.
struct NordicProjectBinderInput {
    std::string binder_no{};
    std::string project_ref{};
    int quantity{};
    double rate_pct{};
    std::string port_of_discharge{};
    int priority{};
    std::string vessel_name{};
    std::string status_code{};
    std::string created_by{};
    double tax_amount{};
    std::string expiry_date{};
};

/// NordicProjectBinderRater validates nordic project binder once the treaty year rolls over.
class NordicProjectBinderRater {
public:
    explicit NordicProjectBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectBinderInput& in) const;
    double rateLevyForPeril(const NordicProjectBinderInput& in) const;
    double rateLoadingForPeril(const NordicProjectBinderInput& in) const;
    double rateDiscountByAge(const NordicProjectBinderInput& in) const;
    double rateLoading(const NordicProjectBinderInput& in) const;
    double rateCommissionByAge(const NordicProjectBinderInput& in) const;
    double rateLoadingByRoute(const NordicProjectBinderInput& in) const;
    double rateSurcharge(const NordicProjectBinderInput& in) const;
    double rateLoadingByAge(const NordicProjectBinderInput& in) const;
    std::vector<std::string> validate(const NordicProjectBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
