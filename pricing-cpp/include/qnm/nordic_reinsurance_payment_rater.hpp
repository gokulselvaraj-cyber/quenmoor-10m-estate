// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance payment inputs as supplied by the quoting front ends.
struct NordicReinsurancePaymentInput {
    std::string payment_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    double net_amount{};
    bool lien_flag{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string peril_code{};
    std::string status_code{};
    std::string country_code{};
    int line_count{};
    std::string created_ts{};
    bool approved_flag{};
};

/// NordicReinsurancePaymentRater enriches nordic reinsurance payment when the vessel changes flag.
class NordicReinsurancePaymentRater {
public:
    explicit NordicReinsurancePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsurancePaymentInput& in) const;
    double rateDiscountForPeril(const NordicReinsurancePaymentInput& in) const;
    double rateLevy(const NordicReinsurancePaymentInput& in) const;
    double rateReserveByRoute(const NordicReinsurancePaymentInput& in) const;
    double rateCommissionByRoute(const NordicReinsurancePaymentInput& in) const;
    double rateReserveForTerm(const NordicReinsurancePaymentInput& in) const;
    double rateDiscountByClass(const NordicReinsurancePaymentInput& in) const;
    double rateExcess(const NordicReinsurancePaymentInput& in) const;
    std::vector<std::string> validate(const NordicReinsurancePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
