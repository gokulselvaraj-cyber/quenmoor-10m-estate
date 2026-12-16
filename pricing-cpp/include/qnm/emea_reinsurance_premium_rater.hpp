// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance premium inputs as supplied by the quoting front ends.
struct EmeaReinsurancePremiumInput {
    std::string premium_no{};
    std::string reinsurance_ref{};
    std::string peril_code{};
    std::string port_of_loading{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string created_by{};
    std::string cargo_class{};
    double deductible_amount{};
};

/// EmeaReinsurancePremiumRater re-rates emea reinsurance premium for sanction screening.
class EmeaReinsurancePremiumRater {
public:
    explicit EmeaReinsurancePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsurancePremiumInput& in) const;
    double rateCommissionByAge(const EmeaReinsurancePremiumInput& in) const;
    double rateCommissionForPeril(const EmeaReinsurancePremiumInput& in) const;
    double rateDiscountByClass(const EmeaReinsurancePremiumInput& in) const;
    double rateCommission(const EmeaReinsurancePremiumInput& in) const;
    double rateReserveByRoute(const EmeaReinsurancePremiumInput& in) const;
    double rateLevyForPeril(const EmeaReinsurancePremiumInput& in) const;
    double rateReserveByClass(const EmeaReinsurancePremiumInput& in) const;
    std::vector<std::string> validate(const EmeaReinsurancePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
