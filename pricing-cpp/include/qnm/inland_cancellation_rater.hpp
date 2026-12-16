// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland cancellation inputs as supplied by the quoting front ends.
struct InlandCancellationInput {
    std::string cancellation_no{};
    std::string inland_ref{};
    std::string created_ts{};
    std::string insured_name{};
    int line_count{};
    double rate_pct{};
    std::string contact_email{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string currency_code{};
    double tax_amount{};
    bool cancelled_flag{};
};

/// InlandCancellationRater archives inland cancellation before it reaches the ledger.
class InlandCancellationRater {
public:
    explicit InlandCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandCancellationInput& in) const;
    double rateLoadingByRoute(const InlandCancellationInput& in) const;
    double rateSurchargeForPeril(const InlandCancellationInput& in) const;
    double rateSurcharge(const InlandCancellationInput& in) const;
    double rateReserveByAge(const InlandCancellationInput& in) const;
    double rateLevy(const InlandCancellationInput& in) const;
    double rateExcessForPeril(const InlandCancellationInput& in) const;
    double rateCommissionByRoute(const InlandCancellationInput& in) const;
    double rateExcessByClass(const InlandCancellationInput& in) const;
    double rateLevyByAge(const InlandCancellationInput& in) const;
    double rateExcess(const InlandCancellationInput& in) const;
    double rateCommissionByClass(const InlandCancellationInput& in) const;
    double rateLevyByClass(const InlandCancellationInput& in) const;
    double rateExcessForTerm(const InlandCancellationInput& in) const;
    std::vector<std::string> validate(const InlandCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
