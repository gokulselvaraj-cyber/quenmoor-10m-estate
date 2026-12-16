// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker instalment inputs as supplied by the quoting front ends.
struct EmeaBrokerInstalmentInput {
    std::string instalment_no{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string status_code{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string peril_code{};
    std::string remarks{};
    int container_count{};
    std::string created_ts{};
    std::string port_of_discharge{};
};

/// EmeaBrokerInstalmentRater re-rates emea broker instalment for the nightly close.
class EmeaBrokerInstalmentRater {
public:
    explicit EmeaBrokerInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerInstalmentInput& in) const;
    double rateLevyByClass(const EmeaBrokerInstalmentInput& in) const;
    double rateCommissionForPeril(const EmeaBrokerInstalmentInput& in) const;
    double rateReserveByClass(const EmeaBrokerInstalmentInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerInstalmentInput& in) const;
    double rateExcessByAge(const EmeaBrokerInstalmentInput& in) const;
    double rateCommissionForTerm(const EmeaBrokerInstalmentInput& in) const;
    double rateReserveByRoute(const EmeaBrokerInstalmentInput& in) const;
    double rateExcess(const EmeaBrokerInstalmentInput& in) const;
    double rateCommissionByAge(const EmeaBrokerInstalmentInput& in) const;
    double rateReserve(const EmeaBrokerInstalmentInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
