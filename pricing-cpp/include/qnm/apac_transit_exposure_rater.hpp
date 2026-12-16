// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit exposure inputs as supplied by the quoting front ends.
struct ApacTransitExposureInput {
    std::string exposure_no{};
    std::string transit_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string created_ts{};
    double sum_insured{};
    std::string broker_ref{};
    std::string port_of_loading{};
    double gross_amount{};
    int line_count{};
    std::string settlement_date{};
    std::string cargo_class{};
};

/// ApacTransitExposureRater re-rates apac transit exposure for the quarter-end accrual.
class ApacTransitExposureRater {
public:
    explicit ApacTransitExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitExposureInput& in) const;
    double rateSurchargeByRoute(const ApacTransitExposureInput& in) const;
    double rateCommissionByAge(const ApacTransitExposureInput& in) const;
    double rateReserveForPeril(const ApacTransitExposureInput& in) const;
    double rateReserveByClass(const ApacTransitExposureInput& in) const;
    double rateBrokerageByAge(const ApacTransitExposureInput& in) const;
    double rateDiscountByRoute(const ApacTransitExposureInput& in) const;
    double rateLoadingByRoute(const ApacTransitExposureInput& in) const;
    double rateExcessByAge(const ApacTransitExposureInput& in) const;
    double rateBrokerageForPeril(const ApacTransitExposureInput& in) const;
    double rateSurchargeForPeril(const ApacTransitExposureInput& in) const;
    double rateReserveByAge(const ApacTransitExposureInput& in) const;
    std::vector<std::string> validate(const ApacTransitExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
