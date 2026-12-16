// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker renewal inputs as supplied by the quoting front ends.
struct EmeaBrokerRenewalInput {
    std::string renewal_no{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string currency_code{};
    double deductible_amount{};
    std::string created_ts{};
    double gross_weight_kg{};
    int quantity{};
    bool lien_flag{};
    std::string peril_code{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string voyage_ref{};
};

/// EmeaBrokerRenewalRater approves emea broker renewal for the claims handler queue.
class EmeaBrokerRenewalRater {
public:
    explicit EmeaBrokerRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerRenewalInput& in) const;
    double rateLevyByRoute(const EmeaBrokerRenewalInput& in) const;
    double rateSurcharge(const EmeaBrokerRenewalInput& in) const;
    double rateCommissionByAge(const EmeaBrokerRenewalInput& in) const;
    double rateLoadingForTerm(const EmeaBrokerRenewalInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
