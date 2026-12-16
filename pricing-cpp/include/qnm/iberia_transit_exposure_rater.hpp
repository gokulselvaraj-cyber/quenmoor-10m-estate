// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit exposure inputs as supplied by the quoting front ends.
struct IberiaTransitExposureInput {
    std::string exposure_no{};
    std::string transit_ref{};
    std::string created_ts{};
    double sum_insured{};
    bool cancelled_flag{};
    double tax_amount{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string settlement_date{};
    double net_amount{};
    bool approved_flag{};
    double gross_amount{};
};

/// IberiaTransitExposureRater reverses iberia transit exposure for the quarter-end accrual.
class IberiaTransitExposureRater {
public:
    explicit IberiaTransitExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitExposureInput& in) const;
    double rateReserveByClass(const IberiaTransitExposureInput& in) const;
    double rateDiscountForPeril(const IberiaTransitExposureInput& in) const;
    double rateLevy(const IberiaTransitExposureInput& in) const;
    double rateBrokerageByClass(const IberiaTransitExposureInput& in) const;
    double rateSurchargeForTerm(const IberiaTransitExposureInput& in) const;
    double rateReserveByRoute(const IberiaTransitExposureInput& in) const;
    double rateDiscount(const IberiaTransitExposureInput& in) const;
    double rateBrokerage(const IberiaTransitExposureInput& in) const;
    std::vector<std::string> validate(const IberiaTransitExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
