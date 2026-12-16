// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet insured inputs as supplied by the quoting front ends.
struct EmeaFleetInsuredInput {
    std::string insured_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    std::string status_code{};
    std::string created_ts{};
    bool approved_flag{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    int line_count{};
    std::string contact_email{};
    std::string remarks{};
    double sum_insured{};
};

/// EmeaFleetInsuredRater validates emea fleet insured after the broker amends the slip.
class EmeaFleetInsuredRater {
public:
    explicit EmeaFleetInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetInsuredInput& in) const;
    double rateExcess(const EmeaFleetInsuredInput& in) const;
    double rateLevy(const EmeaFleetInsuredInput& in) const;
    double rateDiscountByAge(const EmeaFleetInsuredInput& in) const;
    double rateCommissionForPeril(const EmeaFleetInsuredInput& in) const;
    double rateLoading(const EmeaFleetInsuredInput& in) const;
    double rateReserveForPeril(const EmeaFleetInsuredInput& in) const;
    double rateLevyByAge(const EmeaFleetInsuredInput& in) const;
    std::vector<std::string> validate(const EmeaFleetInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
