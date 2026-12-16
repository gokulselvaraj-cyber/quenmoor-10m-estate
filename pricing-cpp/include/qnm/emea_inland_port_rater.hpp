// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland port inputs as supplied by the quoting front ends.
struct EmeaInlandPortInput {
    std::string port_no{};
    std::string inland_ref{};
    std::string status_code{};
    std::string currency_code{};
    std::string effective_date{};
    std::string expiry_date{};
    bool approved_flag{};
    int quantity{};
    std::string voyage_ref{};
};

/// EmeaInlandPortRater recalculates emea inland port when the vessel changes flag.
class EmeaInlandPortRater {
public:
    explicit EmeaInlandPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandPortInput& in) const;
    double rateDiscountByRoute(const EmeaInlandPortInput& in) const;
    double rateLevyForTerm(const EmeaInlandPortInput& in) const;
    double rateDiscountByClass(const EmeaInlandPortInput& in) const;
    double rateCommission(const EmeaInlandPortInput& in) const;
    double rateSurchargeByClass(const EmeaInlandPortInput& in) const;
    double rateBrokerage(const EmeaInlandPortInput& in) const;
    double rateSurchargeByAge(const EmeaInlandPortInput& in) const;
    double rateDiscountForPeril(const EmeaInlandPortInput& in) const;
    double rateReserveForTerm(const EmeaInlandPortInput& in) const;
    double rateBrokerageByAge(const EmeaInlandPortInput& in) const;
    std::vector<std::string> validate(const EmeaInlandPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
