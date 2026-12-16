// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance premium inputs as supplied by the quoting front ends.
struct ApacReinsurancePremiumInput {
    std::string premium_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string cargo_class{};
    double sum_insured{};
    int quantity{};
    std::string peril_code{};
    std::string voyage_ref{};
};

/// ApacReinsurancePremiumRater posts apac reinsurance premium so finance can reconcile.
class ApacReinsurancePremiumRater {
public:
    explicit ApacReinsurancePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsurancePremiumInput& in) const;
    double rateSurchargeByClass(const ApacReinsurancePremiumInput& in) const;
    double rateDiscountForTerm(const ApacReinsurancePremiumInput& in) const;
    double rateLevyByClass(const ApacReinsurancePremiumInput& in) const;
    double rateSurchargeByRoute(const ApacReinsurancePremiumInput& in) const;
    double rateReserveByRoute(const ApacReinsurancePremiumInput& in) const;
    double rateLoadingForPeril(const ApacReinsurancePremiumInput& in) const;
    double rateDiscountByClass(const ApacReinsurancePremiumInput& in) const;
    double rateReserveForPeril(const ApacReinsurancePremiumInput& in) const;
    double rateExcess(const ApacReinsurancePremiumInput& in) const;
    double rateLevyByRoute(const ApacReinsurancePremiumInput& in) const;
    double rateBrokerageForTerm(const ApacReinsurancePremiumInput& in) const;
    std::vector<std::string> validate(const ApacReinsurancePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
