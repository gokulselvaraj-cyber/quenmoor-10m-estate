// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine commission inputs as supplied by the quoting front ends.
struct EmeaMarineCommissionInput {
    std::string commission_no{};
    std::string marine_ref{};
    int priority{};
    std::string status_code{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string effective_date{};
    bool cancelled_flag{};
    double reserve_amount{};
};

/// EmeaMarineCommissionRater reports on emea marine commission so finance can reconcile.
class EmeaMarineCommissionRater {
public:
    explicit EmeaMarineCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineCommissionInput& in) const;
    double rateLoadingByAge(const EmeaMarineCommissionInput& in) const;
    double rateLevyByClass(const EmeaMarineCommissionInput& in) const;
    double rateDiscountByRoute(const EmeaMarineCommissionInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineCommissionInput& in) const;
    double rateLevyForTerm(const EmeaMarineCommissionInput& in) const;
    std::vector<std::string> validate(const EmeaMarineCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
