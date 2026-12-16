// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project exposure inputs as supplied by the quoting front ends.
struct ApacProjectExposureInput {
    std::string exposure_no{};
    std::string project_ref{};
    std::string peril_code{};
    std::string currency_code{};
    std::string effective_date{};
    int container_count{};
    double gross_weight_kg{};
    std::string contact_email{};
    bool approved_flag{};
    std::string remarks{};
};

/// ApacProjectExposureRater extracts apac project exposure for the nightly close.
class ApacProjectExposureRater {
public:
    explicit ApacProjectExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectExposureInput& in) const;
    double rateDiscountByClass(const ApacProjectExposureInput& in) const;
    double rateSurcharge(const ApacProjectExposureInput& in) const;
    double rateBrokerageForPeril(const ApacProjectExposureInput& in) const;
    double rateBrokerageForTerm(const ApacProjectExposureInput& in) const;
    double rateBrokerageByClass(const ApacProjectExposureInput& in) const;
    double rateLevyByClass(const ApacProjectExposureInput& in) const;
    double rateCommission(const ApacProjectExposureInput& in) const;
    double rateReserveByRoute(const ApacProjectExposureInput& in) const;
    double rateSurchargeByAge(const ApacProjectExposureInput& in) const;
    std::vector<std::string> validate(const ApacProjectExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
