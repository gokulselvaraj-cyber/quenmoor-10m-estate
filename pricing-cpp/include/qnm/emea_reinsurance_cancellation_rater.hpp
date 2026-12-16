// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance cancellation inputs as supplied by the quoting front ends.
struct EmeaReinsuranceCancellationInput {
    std::string cancellation_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    double tax_amount{};
    std::string voyage_ref{};
    int line_count{};
    std::string remarks{};
    int quantity{};
    std::string effective_date{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    double gross_amount{};
    std::string cargo_class{};
};

/// EmeaReinsuranceCancellationRater approves emea reinsurance cancellation for the quarter-end accrual.
class EmeaReinsuranceCancellationRater {
public:
    explicit EmeaReinsuranceCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceCancellationInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsuranceCancellationInput& in) const;
    double rateDiscountByAge(const EmeaReinsuranceCancellationInput& in) const;
    double rateDiscountForTerm(const EmeaReinsuranceCancellationInput& in) const;
    double rateCommissionForTerm(const EmeaReinsuranceCancellationInput& in) const;
    double rateBrokerageByRoute(const EmeaReinsuranceCancellationInput& in) const;
    double rateReserveByRoute(const EmeaReinsuranceCancellationInput& in) const;
    double rateExcessByClass(const EmeaReinsuranceCancellationInput& in) const;
    double rateReserveByClass(const EmeaReinsuranceCancellationInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
