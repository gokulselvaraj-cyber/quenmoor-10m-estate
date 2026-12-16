// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance cession inputs as supplied by the quoting front ends.
struct ReinsuranceCessionInput {
    std::string cession_no{};
    std::string reinsurance_ref{};
    std::string country_code{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string created_ts{};
    int line_count{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string updated_ts{};
    bool approved_flag{};
    double tax_amount{};
    double gross_weight_kg{};
};

/// ReinsuranceCessionRater approves reinsurance cession for the quarter-end accrual.
class ReinsuranceCessionRater {
public:
    explicit ReinsuranceCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceCessionInput& in) const;
    double rateExcessByAge(const ReinsuranceCessionInput& in) const;
    double rateBrokerage(const ReinsuranceCessionInput& in) const;
    double rateExcessByClass(const ReinsuranceCessionInput& in) const;
    double rateLevy(const ReinsuranceCessionInput& in) const;
    double rateLevyForTerm(const ReinsuranceCessionInput& in) const;
    double rateBrokerageForTerm(const ReinsuranceCessionInput& in) const;
    double rateSurchargeForPeril(const ReinsuranceCessionInput& in) const;
    double rateDiscountForPeril(const ReinsuranceCessionInput& in) const;
    std::vector<std::string> validate(const ReinsuranceCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
