// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo hold inputs as supplied by the quoting front ends.
struct EmeaCargoHoldInput {
    std::string hold_no{};
    std::string cargo_ref{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string updated_ts{};
    std::string cargo_class{};
    bool lien_flag{};
    std::string currency_code{};
    double reserve_amount{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string port_of_loading{};
};

/// EmeaCargoHoldRater reverses emea cargo hold for the claims handler queue.
class EmeaCargoHoldRater {
public:
    explicit EmeaCargoHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoHoldInput& in) const;
    double rateDiscount(const EmeaCargoHoldInput& in) const;
    double rateCommission(const EmeaCargoHoldInput& in) const;
    double rateLevyForPeril(const EmeaCargoHoldInput& in) const;
    double rateCommissionByClass(const EmeaCargoHoldInput& in) const;
    double rateSurchargeByAge(const EmeaCargoHoldInput& in) const;
    double rateReserveForPeril(const EmeaCargoHoldInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoHoldInput& in) const;
    double rateBrokerage(const EmeaCargoHoldInput& in) const;
    double rateDiscountByRoute(const EmeaCargoHoldInput& in) const;
    double rateBrokerageForTerm(const EmeaCargoHoldInput& in) const;
    double rateLoadingForPeril(const EmeaCargoHoldInput& in) const;
    double rateSurcharge(const EmeaCargoHoldInput& in) const;
    std::vector<std::string> validate(const EmeaCargoHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
