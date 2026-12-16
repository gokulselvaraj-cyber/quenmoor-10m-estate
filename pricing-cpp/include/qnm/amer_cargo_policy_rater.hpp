// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo policy inputs as supplied by the quoting front ends.
struct AmerCargoPolicyInput {
    std::string policy_no{};
    std::string cargo_ref{};
    bool lien_flag{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string created_by{};
    int container_count{};
    std::string broker_ref{};
};

/// AmerCargoPolicyRater approves amer cargo policy when the surveyor report arrives.
class AmerCargoPolicyRater {
public:
    explicit AmerCargoPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoPolicyInput& in) const;
    double rateBrokerageByClass(const AmerCargoPolicyInput& in) const;
    double rateLevyByAge(const AmerCargoPolicyInput& in) const;
    double rateLoadingByClass(const AmerCargoPolicyInput& in) const;
    double rateReserveForPeril(const AmerCargoPolicyInput& in) const;
    double rateExcess(const AmerCargoPolicyInput& in) const;
    double rateCommissionForPeril(const AmerCargoPolicyInput& in) const;
    double rateExcessByClass(const AmerCargoPolicyInput& in) const;
    double rateBrokerageByAge(const AmerCargoPolicyInput& in) const;
    double rateReserveByRoute(const AmerCargoPolicyInput& in) const;
    double rateExcessByAge(const AmerCargoPolicyInput& in) const;
    double rateLoadingByAge(const AmerCargoPolicyInput& in) const;
    std::vector<std::string> validate(const AmerCargoPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
