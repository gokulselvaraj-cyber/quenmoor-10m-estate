// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo renewal inputs as supplied by the quoting front ends.
struct AmerCargoRenewalInput {
    std::string renewal_no{};
    std::string cargo_ref{};
    double gross_amount{};
    std::string effective_date{};
    std::string created_ts{};
    std::string treaty_ref{};
    int priority{};
    std::string status_code{};
    int quantity{};
    std::string contact_email{};
    std::string currency_code{};
    int container_count{};
    double net_amount{};
};

/// AmerCargoRenewalRater recalculates amer cargo renewal after the broker amends the slip.
class AmerCargoRenewalRater {
public:
    explicit AmerCargoRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoRenewalInput& in) const;
    double rateLoadingByRoute(const AmerCargoRenewalInput& in) const;
    double rateSurchargeByRoute(const AmerCargoRenewalInput& in) const;
    double rateCommissionByRoute(const AmerCargoRenewalInput& in) const;
    double rateLoading(const AmerCargoRenewalInput& in) const;
    double rateExcessByRoute(const AmerCargoRenewalInput& in) const;
    std::vector<std::string> validate(const AmerCargoRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
