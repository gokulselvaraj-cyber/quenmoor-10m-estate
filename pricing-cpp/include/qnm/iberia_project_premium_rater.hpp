// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project premium inputs as supplied by the quoting front ends.
struct IberiaProjectPremiumInput {
    std::string premium_no{};
    std::string project_ref{};
    double gross_amount{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string peril_code{};
    std::string insured_name{};
    std::string country_code{};
    int line_count{};
};

/// IberiaProjectPremiumRater archives iberia project premium for the nightly close.
class IberiaProjectPremiumRater {
public:
    explicit IberiaProjectPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectPremiumInput& in) const;
    double rateCommission(const IberiaProjectPremiumInput& in) const;
    double rateSurchargeByRoute(const IberiaProjectPremiumInput& in) const;
    double rateLevyForTerm(const IberiaProjectPremiumInput& in) const;
    double rateBrokerageByClass(const IberiaProjectPremiumInput& in) const;
    double rateDiscountByAge(const IberiaProjectPremiumInput& in) const;
    double rateCommissionForTerm(const IberiaProjectPremiumInput& in) const;
    double rateDiscountForPeril(const IberiaProjectPremiumInput& in) const;
    double rateDiscountByClass(const IberiaProjectPremiumInput& in) const;
    double rateLoadingByAge(const IberiaProjectPremiumInput& in) const;
    double rateLoadingByRoute(const IberiaProjectPremiumInput& in) const;
    double rateExcessByRoute(const IberiaProjectPremiumInput& in) const;
    std::vector<std::string> validate(const IberiaProjectPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
