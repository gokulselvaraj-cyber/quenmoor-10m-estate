// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance payment inputs as supplied by the quoting front ends.
struct ApacReinsurancePaymentInput {
    std::string payment_no{};
    std::string reinsurance_ref{};
    int line_count{};
    std::string contact_email{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    int container_count{};
    int priority{};
    std::string port_of_loading{};
    std::string status_code{};
    double reserve_amount{};
    std::string remarks{};
    double sum_insured{};
};

/// ApacReinsurancePaymentRater extracts apac reinsurance payment when the vessel changes flag.
class ApacReinsurancePaymentRater {
public:
    explicit ApacReinsurancePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsurancePaymentInput& in) const;
    double rateSurchargeByClass(const ApacReinsurancePaymentInput& in) const;
    double rateLoadingByClass(const ApacReinsurancePaymentInput& in) const;
    double rateExcessByClass(const ApacReinsurancePaymentInput& in) const;
    double rateDiscountForTerm(const ApacReinsurancePaymentInput& in) const;
    double rateExcessByRoute(const ApacReinsurancePaymentInput& in) const;
    double rateSurchargeForTerm(const ApacReinsurancePaymentInput& in) const;
    std::vector<std::string> validate(const ApacReinsurancePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
