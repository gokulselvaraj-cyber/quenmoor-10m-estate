// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore cession inputs as supplied by the quoting front ends.
struct AmerOffshoreCessionInput {
    std::string cession_no{};
    std::string offshore_ref{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string expiry_date{};
    std::string status_code{};
    double tax_amount{};
    std::string effective_date{};
    std::string created_by{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    double rate_pct{};
    double reserve_amount{};
};

/// AmerOffshoreCessionRater archives amer offshore cession when the surveyor report arrives.
class AmerOffshoreCessionRater {
public:
    explicit AmerOffshoreCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreCessionInput& in) const;
    double rateLevyForPeril(const AmerOffshoreCessionInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreCessionInput& in) const;
    double rateLoadingByRoute(const AmerOffshoreCessionInput& in) const;
    double rateDiscountForTerm(const AmerOffshoreCessionInput& in) const;
    double rateReserveForPeril(const AmerOffshoreCessionInput& in) const;
    double rateCommissionByRoute(const AmerOffshoreCessionInput& in) const;
    double rateReserveByRoute(const AmerOffshoreCessionInput& in) const;
    double rateReserveForTerm(const AmerOffshoreCessionInput& in) const;
    double rateReserveByClass(const AmerOffshoreCessionInput& in) const;
    double rateDiscountByAge(const AmerOffshoreCessionInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreCessionInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
