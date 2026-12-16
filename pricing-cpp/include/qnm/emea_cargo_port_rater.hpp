// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo port inputs as supplied by the quoting front ends.
struct EmeaCargoPortInput {
    std::string port_no{};
    std::string cargo_ref{};
    double reserve_amount{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string cargo_class{};
};

/// EmeaCargoPortRater flags emea cargo port for the quarter-end accrual.
class EmeaCargoPortRater {
public:
    explicit EmeaCargoPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoPortInput& in) const;
    double rateDiscountByAge(const EmeaCargoPortInput& in) const;
    double rateReserve(const EmeaCargoPortInput& in) const;
    double rateLoadingForPeril(const EmeaCargoPortInput& in) const;
    double rateReserveForPeril(const EmeaCargoPortInput& in) const;
    double rateReserveByAge(const EmeaCargoPortInput& in) const;
    std::vector<std::string> validate(const EmeaCargoPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
