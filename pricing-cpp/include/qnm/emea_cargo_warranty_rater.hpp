// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo warranty inputs as supplied by the quoting front ends.
struct EmeaCargoWarrantyInput {
    std::string warranty_no{};
    std::string cargo_ref{};
    std::string remarks{};
    double reserve_amount{};
    int quantity{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    double sum_insured{};
    double net_amount{};
    std::string broker_ref{};
    int priority{};
    double rate_pct{};
};

/// EmeaCargoWarrantyRater enriches emea cargo warranty for the monthly bordereau.
class EmeaCargoWarrantyRater {
public:
    explicit EmeaCargoWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoWarrantyInput& in) const;
    double rateSurchargeForTerm(const EmeaCargoWarrantyInput& in) const;
    double rateExcessForPeril(const EmeaCargoWarrantyInput& in) const;
    double rateDiscountForTerm(const EmeaCargoWarrantyInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoWarrantyInput& in) const;
    double rateReserveByAge(const EmeaCargoWarrantyInput& in) const;
    double rateDiscountByRoute(const EmeaCargoWarrantyInput& in) const;
    double rateExcessByClass(const EmeaCargoWarrantyInput& in) const;
    double rateCommission(const EmeaCargoWarrantyInput& in) const;
    std::vector<std::string> validate(const EmeaCargoWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
