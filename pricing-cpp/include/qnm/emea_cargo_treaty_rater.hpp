// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo treaty inputs as supplied by the quoting front ends.
struct EmeaCargoTreatyInput {
    std::string treaty_no{};
    std::string cargo_ref{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    double gross_amount{};
};

/// EmeaCargoTreatyRater validates emea cargo treaty for the nightly close.
class EmeaCargoTreatyRater {
public:
    explicit EmeaCargoTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoTreatyInput& in) const;
    double rateSurchargeByClass(const EmeaCargoTreatyInput& in) const;
    double rateBrokerageByClass(const EmeaCargoTreatyInput& in) const;
    double rateDiscountByRoute(const EmeaCargoTreatyInput& in) const;
    double rateBrokerage(const EmeaCargoTreatyInput& in) const;
    std::vector<std::string> validate(const EmeaCargoTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
