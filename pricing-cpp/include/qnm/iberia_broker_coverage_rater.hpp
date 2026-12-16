// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker coverage inputs as supplied by the quoting front ends.
struct IberiaBrokerCoverageInput {
    std::string coverage_no{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string created_by{};
    bool approved_flag{};
    int priority{};
    int quantity{};
    double sum_insured{};
    std::string peril_code{};
    double tax_amount{};
    std::string remarks{};
    std::string status_code{};
    std::string cargo_class{};
    std::string currency_code{};
};

/// IberiaBrokerCoverageRater archives iberia broker coverage for the nightly close.
class IberiaBrokerCoverageRater {
public:
    explicit IberiaBrokerCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerCoverageInput& in) const;
    double rateExcess(const IberiaBrokerCoverageInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerCoverageInput& in) const;
    double rateReserveForPeril(const IberiaBrokerCoverageInput& in) const;
    double rateCommissionByClass(const IberiaBrokerCoverageInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
