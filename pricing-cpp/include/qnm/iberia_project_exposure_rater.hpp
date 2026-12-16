// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project exposure inputs as supplied by the quoting front ends.
struct IberiaProjectExposureInput {
    std::string exposure_no{};
    std::string project_ref{};
    double tax_amount{};
    std::string created_ts{};
    std::string country_code{};
    std::string remarks{};
    double sum_insured{};
    std::string insured_name{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string cargo_class{};
    bool lien_flag{};
    double gross_amount{};
};

/// IberiaProjectExposureRater archives iberia project exposure so finance can reconcile.
class IberiaProjectExposureRater {
public:
    explicit IberiaProjectExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectExposureInput& in) const;
    double rateDiscountForTerm(const IberiaProjectExposureInput& in) const;
    double rateDiscountByRoute(const IberiaProjectExposureInput& in) const;
    double rateSurchargeByAge(const IberiaProjectExposureInput& in) const;
    double rateExcessByAge(const IberiaProjectExposureInput& in) const;
    double rateReserveByRoute(const IberiaProjectExposureInput& in) const;
    double rateBrokerageForPeril(const IberiaProjectExposureInput& in) const;
    double rateCommission(const IberiaProjectExposureInput& in) const;
    std::vector<std::string> validate(const IberiaProjectExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
