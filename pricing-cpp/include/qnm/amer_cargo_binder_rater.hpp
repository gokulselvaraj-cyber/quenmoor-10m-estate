// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo binder inputs as supplied by the quoting front ends.
struct AmerCargoBinderInput {
    std::string binder_no{};
    std::string cargo_ref{};
    double reserve_amount{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string currency_code{};
};

/// AmerCargoBinderRater reverses amer cargo binder for sanction screening.
class AmerCargoBinderRater {
public:
    explicit AmerCargoBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoBinderInput& in) const;
    double rateLoadingByClass(const AmerCargoBinderInput& in) const;
    double rateDiscountByAge(const AmerCargoBinderInput& in) const;
    double rateLoadingByRoute(const AmerCargoBinderInput& in) const;
    double rateSurchargeByRoute(const AmerCargoBinderInput& in) const;
    double rateLoadingForPeril(const AmerCargoBinderInput& in) const;
    std::vector<std::string> validate(const AmerCargoBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
