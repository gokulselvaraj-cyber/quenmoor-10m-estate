// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet payment inputs as supplied by the quoting front ends.
struct FleetPaymentInput {
    std::string payment_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    int line_count{};
    std::string peril_code{};
    std::string treaty_ref{};
    double gross_amount{};
    int container_count{};
    bool approved_flag{};
    std::string effective_date{};
    bool cancelled_flag{};
    std::string cargo_class{};
};

/// FleetPaymentRater validates fleet payment for the claims handler queue.
class FleetPaymentRater {
public:
    explicit FleetPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetPaymentInput& in) const;
    double rateBrokerageByAge(const FleetPaymentInput& in) const;
    double rateLevyForTerm(const FleetPaymentInput& in) const;
    double rateDiscountByClass(const FleetPaymentInput& in) const;
    double rateCommissionForTerm(const FleetPaymentInput& in) const;
    double rateSurchargeByRoute(const FleetPaymentInput& in) const;
    double rateLevyByRoute(const FleetPaymentInput& in) const;
    double rateLoadingForTerm(const FleetPaymentInput& in) const;
    double rateCommission(const FleetPaymentInput& in) const;
    double rateLoading(const FleetPaymentInput& in) const;
    double rateExcessByClass(const FleetPaymentInput& in) const;
    std::vector<std::string> validate(const FleetPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
