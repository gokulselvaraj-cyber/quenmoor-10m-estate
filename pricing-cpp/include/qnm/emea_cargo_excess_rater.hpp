// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo excess inputs as supplied by the quoting front ends.
struct EmeaCargoExcessInput {
    std::string excess_no{};
    std::string cargo_ref{};
    std::string peril_code{};
    bool lien_flag{};
    int quantity{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string effective_date{};
    int line_count{};
    int priority{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string broker_ref{};
};

/// EmeaCargoExcessRater flags emea cargo excess after the broker amends the slip.
class EmeaCargoExcessRater {
public:
    explicit EmeaCargoExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoExcessInput& in) const;
    double rateDiscountForTerm(const EmeaCargoExcessInput& in) const;
    double rateReserveByAge(const EmeaCargoExcessInput& in) const;
    double rateSurcharge(const EmeaCargoExcessInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoExcessInput& in) const;
    double rateExcess(const EmeaCargoExcessInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoExcessInput& in) const;
    double rateLoading(const EmeaCargoExcessInput& in) const;
    double rateExcessByRoute(const EmeaCargoExcessInput& in) const;
    std::vector<std::string> validate(const EmeaCargoExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
