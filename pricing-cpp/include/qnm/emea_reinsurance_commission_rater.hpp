// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance commission inputs as supplied by the quoting front ends.
struct EmeaReinsuranceCommissionInput {
    std::string commission_no{};
    std::string reinsurance_ref{};
    double tax_amount{};
    bool lien_flag{};
    double gross_weight_kg{};
    int quantity{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    int priority{};
    double sum_insured{};
    std::string port_of_loading{};
};

/// EmeaReinsuranceCommissionRater screens emea reinsurance commission when the vessel changes flag.
class EmeaReinsuranceCommissionRater {
public:
    explicit EmeaReinsuranceCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceCommissionInput& in) const;
    double rateSurchargeByAge(const EmeaReinsuranceCommissionInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceCommissionInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceCommissionInput& in) const;
    double rateSurchargeForPeril(const EmeaReinsuranceCommissionInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
