// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore renewal inputs as supplied by the quoting front ends.
struct ApacOffshoreRenewalInput {
    std::string renewal_no{};
    std::string offshore_ref{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string created_by{};
    double rate_pct{};
    std::string effective_date{};
    std::string remarks{};
    std::string country_code{};
    std::string port_of_discharge{};
    double sum_insured{};
    std::string treaty_ref{};
    double net_amount{};
};

/// ApacOffshoreRenewalRater archives apac offshore renewal so finance can reconcile.
class ApacOffshoreRenewalRater {
public:
    explicit ApacOffshoreRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreRenewalInput& in) const;
    double rateSurchargeForTerm(const ApacOffshoreRenewalInput& in) const;
    double rateDiscountByClass(const ApacOffshoreRenewalInput& in) const;
    double rateDiscount(const ApacOffshoreRenewalInput& in) const;
    double rateExcess(const ApacOffshoreRenewalInput& in) const;
    double rateCommissionByRoute(const ApacOffshoreRenewalInput& in) const;
    double rateReserveForTerm(const ApacOffshoreRenewalInput& in) const;
    double rateCommission(const ApacOffshoreRenewalInput& in) const;
    double rateCommissionForTerm(const ApacOffshoreRenewalInput& in) const;
    double rateLoadingForTerm(const ApacOffshoreRenewalInput& in) const;
    double rateCommissionForPeril(const ApacOffshoreRenewalInput& in) const;
    double rateBrokerageByRoute(const ApacOffshoreRenewalInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
