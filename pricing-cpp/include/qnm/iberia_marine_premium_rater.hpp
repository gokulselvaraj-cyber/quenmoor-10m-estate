// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine premium inputs as supplied by the quoting front ends.
struct IberiaMarinePremiumInput {
    std::string premium_no{};
    std::string marine_ref{};
    double net_amount{};
    double reserve_amount{};
    double tax_amount{};
    bool approved_flag{};
    std::string treaty_ref{};
    std::string status_code{};
    bool lien_flag{};
    double deductible_amount{};
    double gross_amount{};
};

/// IberiaMarinePremiumRater enriches iberia marine premium so finance can reconcile.
class IberiaMarinePremiumRater {
public:
    explicit IberiaMarinePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarinePremiumInput& in) const;
    double rateExcessByRoute(const IberiaMarinePremiumInput& in) const;
    double rateDiscountByClass(const IberiaMarinePremiumInput& in) const;
    double rateCommissionForTerm(const IberiaMarinePremiumInput& in) const;
    double rateBrokerageForPeril(const IberiaMarinePremiumInput& in) const;
    double rateCommissionByRoute(const IberiaMarinePremiumInput& in) const;
    double rateLevy(const IberiaMarinePremiumInput& in) const;
    double rateDiscountByAge(const IberiaMarinePremiumInput& in) const;
    double rateLevyByClass(const IberiaMarinePremiumInput& in) const;
    double rateLoadingByAge(const IberiaMarinePremiumInput& in) const;
    double rateExcessByAge(const IberiaMarinePremiumInput& in) const;
    double rateReserveByRoute(const IberiaMarinePremiumInput& in) const;
    double rateDiscountForTerm(const IberiaMarinePremiumInput& in) const;
    double rateLoading(const IberiaMarinePremiumInput& in) const;
    double rateBrokerage(const IberiaMarinePremiumInput& in) const;
    std::vector<std::string> validate(const IberiaMarinePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
