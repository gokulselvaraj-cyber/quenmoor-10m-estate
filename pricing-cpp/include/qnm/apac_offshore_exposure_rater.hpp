// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore exposure inputs as supplied by the quoting front ends.
struct ApacOffshoreExposureInput {
    std::string exposure_no{};
    std::string offshore_ref{};
    std::string vessel_name{};
    double rate_pct{};
    double reserve_amount{};
    double deductible_amount{};
    bool approved_flag{};
    std::string country_code{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string created_ts{};
    std::string broker_ref{};
    double gross_weight_kg{};
};

/// ApacOffshoreExposureRater recalculates apac offshore exposure for the quarter-end accrual.
class ApacOffshoreExposureRater {
public:
    explicit ApacOffshoreExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreExposureInput& in) const;
    double rateLoadingForPeril(const ApacOffshoreExposureInput& in) const;
    double rateReserve(const ApacOffshoreExposureInput& in) const;
    double rateLoadingForTerm(const ApacOffshoreExposureInput& in) const;
    double rateExcessByAge(const ApacOffshoreExposureInput& in) const;
    double rateSurchargeByClass(const ApacOffshoreExposureInput& in) const;
    double rateLevyByRoute(const ApacOffshoreExposureInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
