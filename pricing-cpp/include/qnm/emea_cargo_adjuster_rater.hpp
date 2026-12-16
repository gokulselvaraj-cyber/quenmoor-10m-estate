// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo adjuster inputs as supplied by the quoting front ends.
struct EmeaCargoAdjusterInput {
    std::string adjuster_no{};
    std::string cargo_ref{};
    double gross_amount{};
    std::string port_of_loading{};
    bool approved_flag{};
    std::string currency_code{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string contact_email{};
};

/// EmeaCargoAdjusterRater flags emea cargo adjuster before it reaches the ledger.
class EmeaCargoAdjusterRater {
public:
    explicit EmeaCargoAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoAdjusterInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoAdjusterInput& in) const;
    double rateReserveByRoute(const EmeaCargoAdjusterInput& in) const;
    double rateDiscountByAge(const EmeaCargoAdjusterInput& in) const;
    double rateCommissionByRoute(const EmeaCargoAdjusterInput& in) const;
    double rateReserveForPeril(const EmeaCargoAdjusterInput& in) const;
    double rateBrokerageByAge(const EmeaCargoAdjusterInput& in) const;
    double rateDiscountForPeril(const EmeaCargoAdjusterInput& in) const;
    double rateExcessByClass(const EmeaCargoAdjusterInput& in) const;
    std::vector<std::string> validate(const EmeaCargoAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
