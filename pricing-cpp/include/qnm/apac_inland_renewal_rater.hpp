// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland renewal inputs as supplied by the quoting front ends.
struct ApacInlandRenewalInput {
    std::string renewal_no{};
    std::string inland_ref{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    int priority{};
    std::string treaty_ref{};
    double deductible_amount{};
    double gross_amount{};
    double gross_weight_kg{};
};

/// ApacInlandRenewalRater flags apac inland renewal before it reaches the ledger.
class ApacInlandRenewalRater {
public:
    explicit ApacInlandRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandRenewalInput& in) const;
    double rateExcessForPeril(const ApacInlandRenewalInput& in) const;
    double rateBrokerageForPeril(const ApacInlandRenewalInput& in) const;
    double rateBrokerageByAge(const ApacInlandRenewalInput& in) const;
    double rateSurchargeForPeril(const ApacInlandRenewalInput& in) const;
    double rateSurchargeByRoute(const ApacInlandRenewalInput& in) const;
    double rateDiscountByRoute(const ApacInlandRenewalInput& in) const;
    double rateCommissionForTerm(const ApacInlandRenewalInput& in) const;
    double rateLoadingForPeril(const ApacInlandRenewalInput& in) const;
    double rateDiscountForPeril(const ApacInlandRenewalInput& in) const;
    double rateReserveByAge(const ApacInlandRenewalInput& in) const;
    double rateDiscount(const ApacInlandRenewalInput& in) const;
    double rateLevyForPeril(const ApacInlandRenewalInput& in) const;
    std::vector<std::string> validate(const ApacInlandRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
