// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore exposure inputs as supplied by the quoting front ends.
struct OffshoreExposureInput {
    std::string exposure_no{};
    std::string offshore_ref{};
    double sum_insured{};
    std::string peril_code{};
    std::string port_of_loading{};
    int priority{};
    double tax_amount{};
    std::string contact_email{};
    std::string currency_code{};
};

/// OffshoreExposureRater reverses offshore exposure so finance can reconcile.
class OffshoreExposureRater {
public:
    explicit OffshoreExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreExposureInput& in) const;
    double rateReserveByClass(const OffshoreExposureInput& in) const;
    double rateLoadingForTerm(const OffshoreExposureInput& in) const;
    double rateLevyByAge(const OffshoreExposureInput& in) const;
    double rateLoading(const OffshoreExposureInput& in) const;
    double rateDiscountByRoute(const OffshoreExposureInput& in) const;
    double rateReserveByRoute(const OffshoreExposureInput& in) const;
    double rateLoadingByAge(const OffshoreExposureInput& in) const;
    double rateExcessByClass(const OffshoreExposureInput& in) const;
    double rateSurchargeForPeril(const OffshoreExposureInput& in) const;
    std::vector<std::string> validate(const OffshoreExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
