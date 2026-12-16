// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo statement inputs as supplied by the quoting front ends.
struct AmerCargoStatementInput {
    std::string statement_no{};
    std::string cargo_ref{};
    std::string status_code{};
    std::string peril_code{};
    double gross_amount{};
    double net_amount{};
    int priority{};
    double rate_pct{};
    std::string insured_name{};
};

/// AmerCargoStatementRater posts amer cargo statement when the surveyor report arrives.
class AmerCargoStatementRater {
public:
    explicit AmerCargoStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoStatementInput& in) const;
    double rateDiscountForTerm(const AmerCargoStatementInput& in) const;
    double rateLoadingForTerm(const AmerCargoStatementInput& in) const;
    double rateDiscountByRoute(const AmerCargoStatementInput& in) const;
    double rateBrokerageByAge(const AmerCargoStatementInput& in) const;
    double rateSurcharge(const AmerCargoStatementInput& in) const;
    double rateReserve(const AmerCargoStatementInput& in) const;
    double rateSurchargeForTerm(const AmerCargoStatementInput& in) const;
    double rateExcessForPeril(const AmerCargoStatementInput& in) const;
    double rateDiscountByAge(const AmerCargoStatementInput& in) const;
    double rateBrokerageByRoute(const AmerCargoStatementInput& in) const;
    double rateLevy(const AmerCargoStatementInput& in) const;
    double rateLoading(const AmerCargoStatementInput& in) const;
    double rateCommissionByRoute(const AmerCargoStatementInput& in) const;
    double rateLoadingByClass(const AmerCargoStatementInput& in) const;
    std::vector<std::string> validate(const AmerCargoStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
