// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance payment inputs as supplied by the quoting front ends.
struct IberiaReinsurancePaymentInput {
    std::string payment_no{};
    std::string reinsurance_ref{};
    std::string created_ts{};
    std::string voyage_ref{};
    double rate_pct{};
    double deductible_amount{};
    int quantity{};
    std::string vessel_name{};
    double gross_weight_kg{};
    int line_count{};
    std::string created_by{};
    std::string port_of_discharge{};
};

/// IberiaReinsurancePaymentRater archives iberia reinsurance payment for sanction screening.
class IberiaReinsurancePaymentRater {
public:
    explicit IberiaReinsurancePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsurancePaymentInput& in) const;
    double rateBrokerage(const IberiaReinsurancePaymentInput& in) const;
    double rateLevyForPeril(const IberiaReinsurancePaymentInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsurancePaymentInput& in) const;
    double rateExcess(const IberiaReinsurancePaymentInput& in) const;
    double rateLoadingForPeril(const IberiaReinsurancePaymentInput& in) const;
    double rateCommissionForTerm(const IberiaReinsurancePaymentInput& in) const;
    std::vector<std::string> validate(const IberiaReinsurancePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
