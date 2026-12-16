// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore statement inputs as supplied by the quoting front ends.
struct OffshoreStatementInput {
    std::string statement_no{};
    std::string offshore_ref{};
    std::string updated_ts{};
    std::string remarks{};
    std::string created_ts{};
    int priority{};
    double deductible_amount{};
    double gross_weight_kg{};
    int line_count{};
};

/// OffshoreStatementRater posts offshore statement for the monthly bordereau.
class OffshoreStatementRater {
public:
    explicit OffshoreStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreStatementInput& in) const;
    double rateBrokerageForTerm(const OffshoreStatementInput& in) const;
    double rateLevyByAge(const OffshoreStatementInput& in) const;
    double rateExcessForPeril(const OffshoreStatementInput& in) const;
    double rateExcess(const OffshoreStatementInput& in) const;
    double rateLoading(const OffshoreStatementInput& in) const;
    double rateDiscountByAge(const OffshoreStatementInput& in) const;
    double rateDiscountByRoute(const OffshoreStatementInput& in) const;
    std::vector<std::string> validate(const OffshoreStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
