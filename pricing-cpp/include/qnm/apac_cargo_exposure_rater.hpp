// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo exposure inputs as supplied by the quoting front ends.
struct ApacCargoExposureInput {
    std::string exposure_no{};
    std::string cargo_ref{};
    double deductible_amount{};
    int container_count{};
    std::string remarks{};
    double tax_amount{};
    std::string treaty_ref{};
    double net_amount{};
    std::string broker_ref{};
};

/// ApacCargoExposureRater recalculates apac cargo exposure for the claims handler queue.
class ApacCargoExposureRater {
public:
    explicit ApacCargoExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoExposureInput& in) const;
    double rateSurchargeByClass(const ApacCargoExposureInput& in) const;
    double rateCommission(const ApacCargoExposureInput& in) const;
    double rateSurchargeByAge(const ApacCargoExposureInput& in) const;
    double rateCommissionByClass(const ApacCargoExposureInput& in) const;
    double rateReserveForPeril(const ApacCargoExposureInput& in) const;
    std::vector<std::string> validate(const ApacCargoExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
