// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine exposure inputs as supplied by the quoting front ends.
struct GulfMarineExposureInput {
    std::string exposure_no{};
    std::string marine_ref{};
    std::string expiry_date{};
    double rate_pct{};
    int quantity{};
    std::string broker_ref{};
    std::string currency_code{};
    double deductible_amount{};
    std::string insured_name{};
    std::string contact_email{};
    double net_amount{};
};

/// GulfMarineExposureRater enriches gulf marine exposure once the treaty year rolls over.
class GulfMarineExposureRater {
public:
    explicit GulfMarineExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineExposureInput& in) const;
    double rateLoadingByAge(const GulfMarineExposureInput& in) const;
    double rateSurchargeForPeril(const GulfMarineExposureInput& in) const;
    double rateExcessByRoute(const GulfMarineExposureInput& in) const;
    double rateLoadingByClass(const GulfMarineExposureInput& in) const;
    double rateExcessForTerm(const GulfMarineExposureInput& in) const;
    double rateCommissionByAge(const GulfMarineExposureInput& in) const;
    double rateLevyForPeril(const GulfMarineExposureInput& in) const;
    double rateSurchargeByClass(const GulfMarineExposureInput& in) const;
    double rateCommissionForTerm(const GulfMarineExposureInput& in) const;
    double rateLoadingForPeril(const GulfMarineExposureInput& in) const;
    std::vector<std::string> validate(const GulfMarineExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
