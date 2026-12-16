// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability exposure inputs as supplied by the quoting front ends.
struct ApacLiabilityExposureInput {
    std::string exposure_no{};
    std::string liability_ref{};
    double rate_pct{};
    std::string vessel_name{};
    bool cancelled_flag{};
    int container_count{};
    std::string contact_email{};
    std::string created_ts{};
    std::string status_code{};
    int quantity{};
    double gross_amount{};
};

/// ApacLiabilityExposureRater approves apac liability exposure for sanction screening.
class ApacLiabilityExposureRater {
public:
    explicit ApacLiabilityExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityExposureInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityExposureInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityExposureInput& in) const;
    double rateLevyForTerm(const ApacLiabilityExposureInput& in) const;
    double rateBrokerageByRoute(const ApacLiabilityExposureInput& in) const;
    double rateExcessByAge(const ApacLiabilityExposureInput& in) const;
    double rateReserveForPeril(const ApacLiabilityExposureInput& in) const;
    double rateBrokerageByAge(const ApacLiabilityExposureInput& in) const;
    double rateReserve(const ApacLiabilityExposureInput& in) const;
    double rateDiscountForPeril(const ApacLiabilityExposureInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
