// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland recovery inputs as supplied by the quoting front ends.
struct InlandRecoveryInput {
    std::string recovery_no{};
    std::string inland_ref{};
    std::string currency_code{};
    std::string country_code{};
    std::string updated_ts{};
    std::string effective_date{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string broker_ref{};
    double rate_pct{};
    std::string contact_email{};
    std::string remarks{};
    std::string expiry_date{};
    std::string surveyor_ref{};
};

/// InlandRecoveryRater reconciles inland recovery so finance can reconcile.
class InlandRecoveryRater {
public:
    explicit InlandRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandRecoveryInput& in) const;
    double rateBrokerageForTerm(const InlandRecoveryInput& in) const;
    double rateDiscountByRoute(const InlandRecoveryInput& in) const;
    double rateSurchargeForTerm(const InlandRecoveryInput& in) const;
    double rateCommissionByRoute(const InlandRecoveryInput& in) const;
    std::vector<std::string> validate(const InlandRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
