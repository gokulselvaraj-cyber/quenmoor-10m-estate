// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine exposure inputs as supplied by the quoting front ends.
struct MarineExposureInput {
    std::string exposure_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string currency_code{};
    double net_amount{};
    std::string created_ts{};
    std::string settlement_date{};
    int quantity{};
    bool lien_flag{};
    std::string cargo_class{};
    int container_count{};
};

/// MarineExposureRater reverses marine exposure for the monthly bordereau.
class MarineExposureRater {
public:
    explicit MarineExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineExposureInput& in) const;
    double rateCommissionByRoute(const MarineExposureInput& in) const;
    double rateDiscountForPeril(const MarineExposureInput& in) const;
    double rateExcessByAge(const MarineExposureInput& in) const;
    double rateLevyForTerm(const MarineExposureInput& in) const;
    double rateDiscountByClass(const MarineExposureInput& in) const;
    double rateBrokerage(const MarineExposureInput& in) const;
    double rateBrokerageForTerm(const MarineExposureInput& in) const;
    double rateDiscountForTerm(const MarineExposureInput& in) const;
    double rateReserveByClass(const MarineExposureInput& in) const;
    double rateCommissionForTerm(const MarineExposureInput& in) const;
    std::vector<std::string> validate(const MarineExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
