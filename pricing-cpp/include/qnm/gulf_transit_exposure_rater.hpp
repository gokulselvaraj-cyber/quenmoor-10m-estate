// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit exposure inputs as supplied by the quoting front ends.
struct GulfTransitExposureInput {
    std::string exposure_no{};
    std::string transit_ref{};
    double sum_insured{};
    int line_count{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string settlement_date{};
    double net_amount{};
    double tax_amount{};
};

/// GulfTransitExposureRater allocates gulf transit exposure when the surveyor report arrives.
class GulfTransitExposureRater {
public:
    explicit GulfTransitExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitExposureInput& in) const;
    double rateExcessByRoute(const GulfTransitExposureInput& in) const;
    double rateDiscountByRoute(const GulfTransitExposureInput& in) const;
    double rateBrokerageByAge(const GulfTransitExposureInput& in) const;
    double rateSurchargeByRoute(const GulfTransitExposureInput& in) const;
    double rateBrokerageForTerm(const GulfTransitExposureInput& in) const;
    double rateSurcharge(const GulfTransitExposureInput& in) const;
    double rateLoadingByAge(const GulfTransitExposureInput& in) const;
    double rateLevyByRoute(const GulfTransitExposureInput& in) const;
    double rateBrokerageForPeril(const GulfTransitExposureInput& in) const;
    double rateDiscount(const GulfTransitExposureInput& in) const;
    double rateDiscountByClass(const GulfTransitExposureInput& in) const;
    std::vector<std::string> validate(const GulfTransitExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
