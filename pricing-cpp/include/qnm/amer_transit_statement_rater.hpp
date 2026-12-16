// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit statement inputs as supplied by the quoting front ends.
struct AmerTransitStatementInput {
    std::string statement_no{};
    std::string transit_ref{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string created_by{};
    double net_amount{};
    double rate_pct{};
    std::string contact_email{};
};

/// AmerTransitStatementRater allocates amer transit statement for the nightly close.
class AmerTransitStatementRater {
public:
    explicit AmerTransitStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitStatementInput& in) const;
    double rateLoadingByAge(const AmerTransitStatementInput& in) const;
    double rateSurchargeByRoute(const AmerTransitStatementInput& in) const;
    double rateReserveByRoute(const AmerTransitStatementInput& in) const;
    double rateCommissionByAge(const AmerTransitStatementInput& in) const;
    double rateReserve(const AmerTransitStatementInput& in) const;
    double rateBrokerageByClass(const AmerTransitStatementInput& in) const;
    double rateDiscountByAge(const AmerTransitStatementInput& in) const;
    double rateExcessForPeril(const AmerTransitStatementInput& in) const;
    double rateDiscountForPeril(const AmerTransitStatementInput& in) const;
    std::vector<std::string> validate(const AmerTransitStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
