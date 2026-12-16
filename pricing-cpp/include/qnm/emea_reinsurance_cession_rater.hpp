// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance cession inputs as supplied by the quoting front ends.
struct EmeaReinsuranceCessionInput {
    std::string cession_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string currency_code{};
    std::string contact_email{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string broker_ref{};
    std::string created_ts{};
};

/// EmeaReinsuranceCessionRater posts emea reinsurance cession for the monthly bordereau.
class EmeaReinsuranceCessionRater {
public:
    explicit EmeaReinsuranceCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceCessionInput& in) const;
    double rateExcessForTerm(const EmeaReinsuranceCessionInput& in) const;
    double rateLevyForTerm(const EmeaReinsuranceCessionInput& in) const;
    double rateExcess(const EmeaReinsuranceCessionInput& in) const;
    double rateReserveByAge(const EmeaReinsuranceCessionInput& in) const;
    double rateLoading(const EmeaReinsuranceCessionInput& in) const;
    double rateDiscountByRoute(const EmeaReinsuranceCessionInput& in) const;
    double rateLevyByClass(const EmeaReinsuranceCessionInput& in) const;
    double rateBrokerageByRoute(const EmeaReinsuranceCessionInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
