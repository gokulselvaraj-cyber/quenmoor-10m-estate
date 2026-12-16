// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance exposure inputs as supplied by the quoting front ends.
struct ApacReinsuranceExposureInput {
    std::string exposure_no{};
    std::string reinsurance_ref{};
    std::string currency_code{};
    std::string remarks{};
    std::string created_ts{};
    std::string peril_code{};
    std::string insured_name{};
    std::string expiry_date{};
    double rate_pct{};
    double net_amount{};
    std::string broker_ref{};
    std::string voyage_ref{};
    double tax_amount{};
};

/// ApacReinsuranceExposureRater posts apac reinsurance exposure for the monthly bordereau.
class ApacReinsuranceExposureRater {
public:
    explicit ApacReinsuranceExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceExposureInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceExposureInput& in) const;
    double rateExcessForTerm(const ApacReinsuranceExposureInput& in) const;
    double rateExcessByRoute(const ApacReinsuranceExposureInput& in) const;
    double rateBrokerageByAge(const ApacReinsuranceExposureInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
