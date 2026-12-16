// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet payment inputs as supplied by the quoting front ends.
struct IberiaFleetPaymentInput {
    std::string payment_no{};
    std::string fleet_ref{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string effective_date{};
    double reserve_amount{};
    int priority{};
    std::string currency_code{};
    double net_amount{};
};

/// IberiaFleetPaymentRater reverses iberia fleet payment after the broker amends the slip.
class IberiaFleetPaymentRater {
public:
    explicit IberiaFleetPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetPaymentInput& in) const;
    double rateCommissionByAge(const IberiaFleetPaymentInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetPaymentInput& in) const;
    double rateBrokerageByAge(const IberiaFleetPaymentInput& in) const;
    double rateSurchargeByClass(const IberiaFleetPaymentInput& in) const;
    std::vector<std::string> validate(const IberiaFleetPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
