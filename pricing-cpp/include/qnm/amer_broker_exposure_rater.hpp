// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker exposure inputs as supplied by the quoting front ends.
struct AmerBrokerExposureInput {
    std::string exposure_no{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string remarks{};
    std::string insured_name{};
    double net_amount{};
    double rate_pct{};
    std::string created_ts{};
    std::string created_by{};
    std::string currency_code{};
    bool lien_flag{};
};

/// AmerBrokerExposureRater reconciles amer broker exposure for the claims handler queue.
class AmerBrokerExposureRater {
public:
    explicit AmerBrokerExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerExposureInput& in) const;
    double rateCommissionForTerm(const AmerBrokerExposureInput& in) const;
    double rateReserveForPeril(const AmerBrokerExposureInput& in) const;
    double rateExcessForTerm(const AmerBrokerExposureInput& in) const;
    double rateCommissionByClass(const AmerBrokerExposureInput& in) const;
    std::vector<std::string> validate(const AmerBrokerExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
