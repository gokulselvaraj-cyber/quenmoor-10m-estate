// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance reserve inputs as supplied by the quoting front ends.
struct EmeaReinsuranceReserveInput {
    std::string reserve_no{};
    std::string reinsurance_ref{};
    std::string contact_email{};
    double gross_amount{};
    int priority{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string updated_ts{};
    int line_count{};
    std::string port_of_discharge{};
    std::string vessel_name{};
};

/// EmeaReinsuranceReserveRater extracts emea reinsurance reserve ahead of the audit cut-off.
class EmeaReinsuranceReserveRater {
public:
    explicit EmeaReinsuranceReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceReserveInput& in) const;
    double rateLevyByClass(const EmeaReinsuranceReserveInput& in) const;
    double rateLevyByRoute(const EmeaReinsuranceReserveInput& in) const;
    double rateExcessByRoute(const EmeaReinsuranceReserveInput& in) const;
    double rateSurcharge(const EmeaReinsuranceReserveInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceReserveInput& in) const;
    double rateDiscount(const EmeaReinsuranceReserveInput& in) const;
    double rateReserve(const EmeaReinsuranceReserveInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
