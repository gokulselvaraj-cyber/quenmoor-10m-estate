// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo commission inputs as supplied by the quoting front ends.
struct EmeaCargoCommissionInput {
    std::string commission_no{};
    std::string cargo_ref{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    double net_amount{};
    int line_count{};
    std::string settlement_date{};
    std::string broker_ref{};
    std::string voyage_ref{};
};

/// EmeaCargoCommissionRater re-rates emea cargo commission when the vessel changes flag.
class EmeaCargoCommissionRater {
public:
    explicit EmeaCargoCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoCommissionInput& in) const;
    double rateLoadingByClass(const EmeaCargoCommissionInput& in) const;
    double rateExcessByAge(const EmeaCargoCommissionInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoCommissionInput& in) const;
    double rateSurchargeForPeril(const EmeaCargoCommissionInput& in) const;
    double rateDiscountForPeril(const EmeaCargoCommissionInput& in) const;
    double rateLevy(const EmeaCargoCommissionInput& in) const;
    double rateLevyForTerm(const EmeaCargoCommissionInput& in) const;
    double rateDiscountByClass(const EmeaCargoCommissionInput& in) const;
    double rateCommissionByClass(const EmeaCargoCommissionInput& in) const;
    std::vector<std::string> validate(const EmeaCargoCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
