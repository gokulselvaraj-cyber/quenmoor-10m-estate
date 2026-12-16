// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project rate inputs as supplied by the quoting front ends.
struct IberiaProjectRateInput {
    std::string rate_no{};
    std::string project_ref{};
    std::string created_ts{};
    std::string cargo_class{};
    std::string insured_name{};
    std::string currency_code{};
    int container_count{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string contact_email{};
    double rate_pct{};
    bool lien_flag{};
    int priority{};
};

/// IberiaProjectRateRater posts iberia project rate after the broker amends the slip.
class IberiaProjectRateRater {
public:
    explicit IberiaProjectRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectRateInput& in) const;
    double rateReserveForPeril(const IberiaProjectRateInput& in) const;
    double rateSurchargeByRoute(const IberiaProjectRateInput& in) const;
    double rateCommissionByClass(const IberiaProjectRateInput& in) const;
    double rateBrokerageByRoute(const IberiaProjectRateInput& in) const;
    double rateReserveByAge(const IberiaProjectRateInput& in) const;
    double rateLevyByAge(const IberiaProjectRateInput& in) const;
    double rateLoadingByAge(const IberiaProjectRateInput& in) const;
    double rateDiscountForTerm(const IberiaProjectRateInput& in) const;
    double rateLoadingForPeril(const IberiaProjectRateInput& in) const;
    double rateCommissionByAge(const IberiaProjectRateInput& in) const;
    double rateExcess(const IberiaProjectRateInput& in) const;
    double rateLevyByClass(const IberiaProjectRateInput& in) const;
    double rateReserveForTerm(const IberiaProjectRateInput& in) const;
    double rateSurcharge(const IberiaProjectRateInput& in) const;
    std::vector<std::string> validate(const IberiaProjectRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
