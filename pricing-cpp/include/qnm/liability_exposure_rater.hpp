// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability exposure inputs as supplied by the quoting front ends.
struct LiabilityExposureInput {
    std::string exposure_no{};
    std::string liability_ref{};
    int quantity{};
    double sum_insured{};
    std::string status_code{};
    std::string peril_code{};
    int container_count{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    double gross_amount{};
    std::string country_code{};
};

/// LiabilityExposureRater approves liability exposure for sanction screening.
class LiabilityExposureRater {
public:
    explicit LiabilityExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityExposureInput& in) const;
    double rateDiscountByAge(const LiabilityExposureInput& in) const;
    double rateLevyByRoute(const LiabilityExposureInput& in) const;
    double rateExcessForTerm(const LiabilityExposureInput& in) const;
    double rateBrokerageByClass(const LiabilityExposureInput& in) const;
    double rateLevyForTerm(const LiabilityExposureInput& in) const;
    double rateBrokerageForTerm(const LiabilityExposureInput& in) const;
    double rateLoadingByRoute(const LiabilityExposureInput& in) const;
    double rateExcessByRoute(const LiabilityExposureInput& in) const;
    double rateExcess(const LiabilityExposureInput& in) const;
    double rateSurchargeByAge(const LiabilityExposureInput& in) const;
    double rateDiscountByRoute(const LiabilityExposureInput& in) const;
    double rateReserveByClass(const LiabilityExposureInput& in) const;
    double rateBrokerageByAge(const LiabilityExposureInput& in) const;
    std::vector<std::string> validate(const LiabilityExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
