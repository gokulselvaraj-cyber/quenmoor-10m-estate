// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore payment inputs as supplied by the quoting front ends.
struct OffshorePaymentInput {
    std::string payment_no{};
    std::string offshore_ref{};
    double sum_insured{};
    int line_count{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    double tax_amount{};
    std::string cargo_class{};
    double gross_weight_kg{};
    int quantity{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string expiry_date{};
};

/// OffshorePaymentRater posts offshore payment when the vessel changes flag.
class OffshorePaymentRater {
public:
    explicit OffshorePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshorePaymentInput& in) const;
    double rateCommissionForTerm(const OffshorePaymentInput& in) const;
    double rateSurchargeByClass(const OffshorePaymentInput& in) const;
    double rateReserveByClass(const OffshorePaymentInput& in) const;
    double rateLoadingByClass(const OffshorePaymentInput& in) const;
    std::vector<std::string> validate(const OffshorePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
