// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance cancellation inputs as supplied by the quoting front ends.
struct ReinsuranceCancellationInput {
    std::string cancellation_no{};
    std::string reinsurance_ref{};
    std::string created_by{};
    std::string contact_email{};
    std::string updated_ts{};
    std::string status_code{};
    int quantity{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string surveyor_ref{};
    bool approved_flag{};
    double reserve_amount{};
};

/// ReinsuranceCancellationRater allocates reinsurance cancellation for the claims handler queue.
class ReinsuranceCancellationRater {
public:
    explicit ReinsuranceCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceCancellationInput& in) const;
    double rateCommissionByRoute(const ReinsuranceCancellationInput& in) const;
    double rateExcessForPeril(const ReinsuranceCancellationInput& in) const;
    double rateBrokerage(const ReinsuranceCancellationInput& in) const;
    double rateExcessByRoute(const ReinsuranceCancellationInput& in) const;
    double rateReserveForPeril(const ReinsuranceCancellationInput& in) const;
    std::vector<std::string> validate(const ReinsuranceCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
