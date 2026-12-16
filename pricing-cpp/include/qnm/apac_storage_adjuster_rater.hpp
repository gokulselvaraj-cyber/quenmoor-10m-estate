// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage adjuster inputs as supplied by the quoting front ends.
struct ApacStorageAdjusterInput {
    std::string adjuster_no{};
    std::string storage_ref{};
    int priority{};
    bool approved_flag{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string created_by{};
    double sum_insured{};
    std::string contact_email{};
    int container_count{};
    std::string port_of_discharge{};
    double tax_amount{};
    double rate_pct{};
};

/// ApacStorageAdjusterRater allocates apac storage adjuster when the vessel changes flag.
class ApacStorageAdjusterRater {
public:
    explicit ApacStorageAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageAdjusterInput& in) const;
    double rateBrokerageForPeril(const ApacStorageAdjusterInput& in) const;
    double rateSurchargeByRoute(const ApacStorageAdjusterInput& in) const;
    double rateBrokerageByRoute(const ApacStorageAdjusterInput& in) const;
    double rateDiscountForPeril(const ApacStorageAdjusterInput& in) const;
    double rateLoadingByAge(const ApacStorageAdjusterInput& in) const;
    double rateLoadingByRoute(const ApacStorageAdjusterInput& in) const;
    std::vector<std::string> validate(const ApacStorageAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
