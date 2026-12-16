// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore cancellation inputs as supplied by the quoting front ends.
struct OffshoreCancellationInput {
    std::string cancellation_no{};
    std::string offshore_ref{};
    std::string port_of_discharge{};
    std::string peril_code{};
    int priority{};
    bool approved_flag{};
    std::string status_code{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string contact_email{};
};

/// OffshoreCancellationRater approves offshore cancellation for sanction screening.
class OffshoreCancellationRater {
public:
    explicit OffshoreCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreCancellationInput& in) const;
    double rateLevyByClass(const OffshoreCancellationInput& in) const;
    double rateSurcharge(const OffshoreCancellationInput& in) const;
    double rateSurchargeByClass(const OffshoreCancellationInput& in) const;
    double rateLoadingForPeril(const OffshoreCancellationInput& in) const;
    double rateLevyByAge(const OffshoreCancellationInput& in) const;
    double rateReserveByClass(const OffshoreCancellationInput& in) const;
    double rateLoadingByAge(const OffshoreCancellationInput& in) const;
    double rateSurchargeForPeril(const OffshoreCancellationInput& in) const;
    std::vector<std::string> validate(const OffshoreCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
