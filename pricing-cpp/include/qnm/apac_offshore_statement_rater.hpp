// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore statement inputs as supplied by the quoting front ends.
struct ApacOffshoreStatementInput {
    std::string statement_no{};
    std::string offshore_ref{};
    std::string updated_ts{};
    std::string voyage_ref{};
    double deductible_amount{};
    int container_count{};
    double gross_weight_kg{};
    std::string currency_code{};
    bool cancelled_flag{};
    double reserve_amount{};
};

/// ApacOffshoreStatementRater posts apac offshore statement for the quarter-end accrual.
class ApacOffshoreStatementRater {
public:
    explicit ApacOffshoreStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreStatementInput& in) const;
    double rateDiscount(const ApacOffshoreStatementInput& in) const;
    double rateDiscountByAge(const ApacOffshoreStatementInput& in) const;
    double rateBrokerageForTerm(const ApacOffshoreStatementInput& in) const;
    double rateCommission(const ApacOffshoreStatementInput& in) const;
    double rateLevyByAge(const ApacOffshoreStatementInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreStatementInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
