// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker exposure inputs as supplied by the quoting front ends.
struct NordicBrokerExposureInput {
    std::string exposure_no{};
    std::string broker_ref{};
    double tax_amount{};
    int container_count{};
    std::string created_ts{};
    std::string insured_name{};
    std::string cargo_class{};
    int quantity{};
    double gross_weight_kg{};
};

/// NordicBrokerExposureRater re-rates nordic broker exposure for the claims handler queue.
class NordicBrokerExposureRater {
public:
    explicit NordicBrokerExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerExposureInput& in) const;
    double rateLoading(const NordicBrokerExposureInput& in) const;
    double rateReserveForTerm(const NordicBrokerExposureInput& in) const;
    double rateCommission(const NordicBrokerExposureInput& in) const;
    double rateLevyByRoute(const NordicBrokerExposureInput& in) const;
    double rateBrokerageByAge(const NordicBrokerExposureInput& in) const;
    std::vector<std::string> validate(const NordicBrokerExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
