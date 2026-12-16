// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo rate inputs as supplied by the quoting front ends.
struct ApacCargoRateInput {
    std::string rate_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    std::string status_code{};
    double rate_pct{};
    int container_count{};
    std::string country_code{};
    std::string contact_email{};
    int quantity{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string port_of_discharge{};
};

/// ApacCargoRateRater loads apac cargo rate after the broker amends the slip.
class ApacCargoRateRater {
public:
    explicit ApacCargoRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoRateInput& in) const;
    double rateDiscountForTerm(const ApacCargoRateInput& in) const;
    double rateDiscountByRoute(const ApacCargoRateInput& in) const;
    double rateLevyByRoute(const ApacCargoRateInput& in) const;
    double rateCommissionForPeril(const ApacCargoRateInput& in) const;
    double rateExcess(const ApacCargoRateInput& in) const;
    double rateExcessByRoute(const ApacCargoRateInput& in) const;
    double rateLoadingForTerm(const ApacCargoRateInput& in) const;
    double rateSurcharge(const ApacCargoRateInput& in) const;
    double rateReserveByClass(const ApacCargoRateInput& in) const;
    std::vector<std::string> validate(const ApacCargoRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
