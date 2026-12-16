// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance premium inputs as supplied by the quoting front ends.
struct IberiaReinsurancePremiumInput {
    std::string premium_no{};
    std::string reinsurance_ref{};
    int quantity{};
    std::string country_code{};
    std::string voyage_ref{};
    int line_count{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string settlement_date{};
};

/// IberiaReinsurancePremiumRater flags iberia reinsurance premium when the vessel changes flag.
class IberiaReinsurancePremiumRater {
public:
    explicit IberiaReinsurancePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsurancePremiumInput& in) const;
    double rateSurchargeForPeril(const IberiaReinsurancePremiumInput& in) const;
    double rateDiscountByRoute(const IberiaReinsurancePremiumInput& in) const;
    double rateSurchargeByClass(const IberiaReinsurancePremiumInput& in) const;
    double rateBrokerageForTerm(const IberiaReinsurancePremiumInput& in) const;
    double rateDiscountByAge(const IberiaReinsurancePremiumInput& in) const;
    double rateLoading(const IberiaReinsurancePremiumInput& in) const;
    double rateCommissionForTerm(const IberiaReinsurancePremiumInput& in) const;
    double rateCommissionByClass(const IberiaReinsurancePremiumInput& in) const;
    double rateDiscountByClass(const IberiaReinsurancePremiumInput& in) const;
    double rateLevyByAge(const IberiaReinsurancePremiumInput& in) const;
    double rateLevyByRoute(const IberiaReinsurancePremiumInput& in) const;
    std::vector<std::string> validate(const IberiaReinsurancePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
