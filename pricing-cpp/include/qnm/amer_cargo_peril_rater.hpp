// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo peril inputs as supplied by the quoting front ends.
struct AmerCargoPerilInput {
    std::string peril_no{};
    std::string cargo_ref{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    int line_count{};
    int quantity{};
    std::string port_of_discharge{};
    int priority{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string expiry_date{};
};

/// AmerCargoPerilRater allocates amer cargo peril ahead of the audit cut-off.
class AmerCargoPerilRater {
public:
    explicit AmerCargoPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoPerilInput& in) const;
    double rateDiscountForTerm(const AmerCargoPerilInput& in) const;
    double rateLoadingForTerm(const AmerCargoPerilInput& in) const;
    double rateSurchargeByRoute(const AmerCargoPerilInput& in) const;
    double rateDiscountForPeril(const AmerCargoPerilInput& in) const;
    double rateExcessForPeril(const AmerCargoPerilInput& in) const;
    double rateSurchargeForPeril(const AmerCargoPerilInput& in) const;
    double rateBrokerage(const AmerCargoPerilInput& in) const;
    double rateLevyForTerm(const AmerCargoPerilInput& in) const;
    double rateCommission(const AmerCargoPerilInput& in) const;
    double rateCommissionForTerm(const AmerCargoPerilInput& in) const;
    double rateCommissionByRoute(const AmerCargoPerilInput& in) const;
    std::vector<std::string> validate(const AmerCargoPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
