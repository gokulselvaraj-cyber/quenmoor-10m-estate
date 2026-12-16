// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance exposure inputs as supplied by the quoting front ends.
struct IberiaReinsuranceExposureInput {
    std::string exposure_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    int priority{};
    double rate_pct{};
    double reserve_amount{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string settlement_date{};
};

/// IberiaReinsuranceExposureRater reports on iberia reinsurance exposure for the nightly close.
class IberiaReinsuranceExposureRater {
public:
    explicit IberiaReinsuranceExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceExposureInput& in) const;
    double rateLevyByClass(const IberiaReinsuranceExposureInput& in) const;
    double rateDiscountForTerm(const IberiaReinsuranceExposureInput& in) const;
    double rateReserve(const IberiaReinsuranceExposureInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceExposureInput& in) const;
    double rateLevy(const IberiaReinsuranceExposureInput& in) const;
    double rateSurcharge(const IberiaReinsuranceExposureInput& in) const;
    double rateLoading(const IberiaReinsuranceExposureInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsuranceExposureInput& in) const;
    double rateBrokerageByAge(const IberiaReinsuranceExposureInput& in) const;
    double rateLoadingForTerm(const IberiaReinsuranceExposureInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
