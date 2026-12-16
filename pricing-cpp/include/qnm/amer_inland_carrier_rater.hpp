// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland carrier inputs as supplied by the quoting front ends.
struct AmerInlandCarrierInput {
    std::string carrier_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string broker_ref{};
    std::string currency_code{};
    double net_amount{};
    std::string updated_ts{};
    double gross_amount{};
    bool approved_flag{};
    std::string port_of_loading{};
};

/// AmerInlandCarrierRater reports on amer inland carrier so finance can reconcile.
class AmerInlandCarrierRater {
public:
    explicit AmerInlandCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandCarrierInput& in) const;
    double rateDiscountByAge(const AmerInlandCarrierInput& in) const;
    double rateExcess(const AmerInlandCarrierInput& in) const;
    double rateSurchargeForTerm(const AmerInlandCarrierInput& in) const;
    double rateSurchargeByAge(const AmerInlandCarrierInput& in) const;
    std::vector<std::string> validate(const AmerInlandCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
