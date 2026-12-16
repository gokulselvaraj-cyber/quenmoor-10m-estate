// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo reserve inputs as supplied by the quoting front ends.
struct EmeaCargoReserveInput {
    std::string reserve_no{};
    std::string cargo_ref{};
    double deductible_amount{};
    std::string broker_ref{};
    double tax_amount{};
    std::string currency_code{};
    std::string vessel_name{};
    double rate_pct{};
    std::string effective_date{};
    std::string port_of_loading{};
};

/// EmeaCargoReserveRater reconciles emea cargo reserve for the claims handler queue.
class EmeaCargoReserveRater {
public:
    explicit EmeaCargoReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoReserveInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoReserveInput& in) const;
    double rateReserveByAge(const EmeaCargoReserveInput& in) const;
    double rateLoadingForPeril(const EmeaCargoReserveInput& in) const;
    double rateDiscountByAge(const EmeaCargoReserveInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoReserveInput& in) const;
    double rateBrokerageByAge(const EmeaCargoReserveInput& in) const;
    double rateLevyByAge(const EmeaCargoReserveInput& in) const;
    double rateDiscountByClass(const EmeaCargoReserveInput& in) const;
    double rateExcessByClass(const EmeaCargoReserveInput& in) const;
    double rateReserveForTerm(const EmeaCargoReserveInput& in) const;
    std::vector<std::string> validate(const EmeaCargoReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
