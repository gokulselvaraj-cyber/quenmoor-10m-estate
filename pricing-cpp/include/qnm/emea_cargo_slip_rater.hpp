// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo slip inputs as supplied by the quoting front ends.
struct EmeaCargoSlipInput {
    std::string slip_no{};
    std::string cargo_ref{};
    int quantity{};
    std::string cargo_class{};
    int priority{};
    std::string port_of_loading{};
    std::string vessel_name{};
    double sum_insured{};
    std::string effective_date{};
    double gross_weight_kg{};
};

/// EmeaCargoSlipRater recalculates emea cargo slip for the claims handler queue.
class EmeaCargoSlipRater {
public:
    explicit EmeaCargoSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoSlipInput& in) const;
    double rateDiscountByRoute(const EmeaCargoSlipInput& in) const;
    double rateSurchargeForPeril(const EmeaCargoSlipInput& in) const;
    double rateCommissionForTerm(const EmeaCargoSlipInput& in) const;
    double rateReserveByRoute(const EmeaCargoSlipInput& in) const;
    double rateLevyByAge(const EmeaCargoSlipInput& in) const;
    double rateReserveByAge(const EmeaCargoSlipInput& in) const;
    double rateExcessForPeril(const EmeaCargoSlipInput& in) const;
    std::vector<std::string> validate(const EmeaCargoSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
