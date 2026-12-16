// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker statement inputs as supplied by the quoting front ends.
struct IberiaBrokerStatementInput {
    std::string statement_no{};
    std::string broker_ref{};
    std::string status_code{};
    int line_count{};
    double net_amount{};
    double deductible_amount{};
    std::string settlement_date{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string country_code{};
    bool cancelled_flag{};
};

/// IberiaBrokerStatementRater reverses iberia broker statement for the nightly close.
class IberiaBrokerStatementRater {
public:
    explicit IberiaBrokerStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerStatementInput& in) const;
    double rateSurchargeForTerm(const IberiaBrokerStatementInput& in) const;
    double rateCommissionByAge(const IberiaBrokerStatementInput& in) const;
    double rateLoadingByAge(const IberiaBrokerStatementInput& in) const;
    double rateDiscountByClass(const IberiaBrokerStatementInput& in) const;
    double rateSurchargeByAge(const IberiaBrokerStatementInput& in) const;
    double rateExcess(const IberiaBrokerStatementInput& in) const;
    double rateBrokerageByClass(const IberiaBrokerStatementInput& in) const;
    double rateLoadingForTerm(const IberiaBrokerStatementInput& in) const;
    double rateReserveForTerm(const IberiaBrokerStatementInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerStatementInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
