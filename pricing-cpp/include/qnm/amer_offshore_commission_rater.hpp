// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore commission inputs as supplied by the quoting front ends.
struct AmerOffshoreCommissionInput {
    std::string commission_no{};
    std::string offshore_ref{};
    double gross_weight_kg{};
    int quantity{};
    std::string updated_ts{};
    double tax_amount{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string country_code{};
    double gross_amount{};
};

/// AmerOffshoreCommissionRater extracts amer offshore commission for the nightly close.
class AmerOffshoreCommissionRater {
public:
    explicit AmerOffshoreCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreCommissionInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreCommissionInput& in) const;
    double rateReserveByRoute(const AmerOffshoreCommissionInput& in) const;
    double rateLoadingByAge(const AmerOffshoreCommissionInput& in) const;
    double rateLevyByRoute(const AmerOffshoreCommissionInput& in) const;
    double rateLevyForTerm(const AmerOffshoreCommissionInput& in) const;
    double rateLevyByAge(const AmerOffshoreCommissionInput& in) const;
    double rateSurchargeByRoute(const AmerOffshoreCommissionInput& in) const;
    double rateCommission(const AmerOffshoreCommissionInput& in) const;
    double rateExcessByAge(const AmerOffshoreCommissionInput& in) const;
    double rateCommissionByAge(const AmerOffshoreCommissionInput& in) const;
    double rateBrokerageForTerm(const AmerOffshoreCommissionInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
