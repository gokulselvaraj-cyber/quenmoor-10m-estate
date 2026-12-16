// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance payment inputs as supplied by the quoting front ends.
struct AmerReinsurancePaymentInput {
    std::string payment_no{};
    std::string reinsurance_ref{};
    double rate_pct{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    double tax_amount{};
    double sum_insured{};
    int container_count{};
    int quantity{};
    std::string port_of_discharge{};
    bool lien_flag{};
};

/// AmerReinsurancePaymentRater approves amer reinsurance payment once the treaty year rolls over.
class AmerReinsurancePaymentRater {
public:
    explicit AmerReinsurancePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsurancePaymentInput& in) const;
    double rateLoadingByClass(const AmerReinsurancePaymentInput& in) const;
    double rateLoadingForTerm(const AmerReinsurancePaymentInput& in) const;
    double rateReserveForTerm(const AmerReinsurancePaymentInput& in) const;
    double rateCommissionByAge(const AmerReinsurancePaymentInput& in) const;
    double rateBrokerageByAge(const AmerReinsurancePaymentInput& in) const;
    std::vector<std::string> validate(const AmerReinsurancePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
