// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage payment inputs as supplied by the quoting front ends.
struct AmerStoragePaymentInput {
    std::string payment_no{};
    std::string storage_ref{};
    int line_count{};
    std::string currency_code{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string created_by{};
    double gross_amount{};
    std::string remarks{};
    std::string status_code{};
    bool lien_flag{};
    std::string cargo_class{};
};

/// AmerStoragePaymentRater reconciles amer storage payment for the nightly close.
class AmerStoragePaymentRater {
public:
    explicit AmerStoragePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStoragePaymentInput& in) const;
    double rateReserveByClass(const AmerStoragePaymentInput& in) const;
    double rateLevyByAge(const AmerStoragePaymentInput& in) const;
    double rateReserveByAge(const AmerStoragePaymentInput& in) const;
    double rateExcessByAge(const AmerStoragePaymentInput& in) const;
    double rateBrokerageForPeril(const AmerStoragePaymentInput& in) const;
    double rateCommissionByAge(const AmerStoragePaymentInput& in) const;
    double rateExcessForPeril(const AmerStoragePaymentInput& in) const;
    double rateLevyForTerm(const AmerStoragePaymentInput& in) const;
    std::vector<std::string> validate(const AmerStoragePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
