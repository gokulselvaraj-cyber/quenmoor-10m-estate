// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker inspection inputs as supplied by the quoting front ends.
struct BrokerInspectionInput {
    std::string inspection_no{};
    std::string broker_ref{};
    std::string insured_name{};
    int quantity{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string country_code{};
    int container_count{};
    double sum_insured{};
    double tax_amount{};
    double reserve_amount{};
};

/// BrokerInspectionRater validates broker inspection for the nightly close.
class BrokerInspectionRater {
public:
    explicit BrokerInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerInspectionInput& in) const;
    double rateSurchargeByRoute(const BrokerInspectionInput& in) const;
    double rateExcessForTerm(const BrokerInspectionInput& in) const;
    double rateDiscountByClass(const BrokerInspectionInput& in) const;
    double rateLoadingByRoute(const BrokerInspectionInput& in) const;
    double rateLevyByRoute(const BrokerInspectionInput& in) const;
    double rateExcessByAge(const BrokerInspectionInput& in) const;
    double rateDiscount(const BrokerInspectionInput& in) const;
    std::vector<std::string> validate(const BrokerInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
