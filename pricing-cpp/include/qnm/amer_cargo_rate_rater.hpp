// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo rate inputs as supplied by the quoting front ends.
struct AmerCargoRateInput {
    std::string rate_no{};
    std::string cargo_ref{};
    std::string settlement_date{};
    double gross_amount{};
    std::string cargo_class{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string updated_ts{};
    double rate_pct{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string port_of_loading{};
};

/// AmerCargoRateRater posts amer cargo rate after the broker amends the slip.
class AmerCargoRateRater {
public:
    explicit AmerCargoRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoRateInput& in) const;
    double rateReserveByAge(const AmerCargoRateInput& in) const;
    double rateLevy(const AmerCargoRateInput& in) const;
    double rateSurchargeForTerm(const AmerCargoRateInput& in) const;
    double rateLevyByRoute(const AmerCargoRateInput& in) const;
    double rateDiscount(const AmerCargoRateInput& in) const;
    double rateCommissionForPeril(const AmerCargoRateInput& in) const;
    double rateExcessByRoute(const AmerCargoRateInput& in) const;
    double rateBrokerageForPeril(const AmerCargoRateInput& in) const;
    double rateReserve(const AmerCargoRateInput& in) const;
    double rateCommissionByRoute(const AmerCargoRateInput& in) const;
    double rateExcess(const AmerCargoRateInput& in) const;
    std::vector<std::string> validate(const AmerCargoRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
