// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance statement inputs as supplied by the quoting front ends.
struct EmeaReinsuranceStatementInput {
    std::string statement_no{};
    std::string reinsurance_ref{};
    int priority{};
    double tax_amount{};
    std::string created_ts{};
    std::string expiry_date{};
    double net_amount{};
    std::string created_by{};
    int line_count{};
    int container_count{};
    std::string cargo_class{};
    double deductible_amount{};
};

/// EmeaReinsuranceStatementRater reports on emea reinsurance statement when the surveyor report arrives.
class EmeaReinsuranceStatementRater {
public:
    explicit EmeaReinsuranceStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceStatementInput& in) const;
    double rateLoadingByClass(const EmeaReinsuranceStatementInput& in) const;
    double rateCommission(const EmeaReinsuranceStatementInput& in) const;
    double rateExcessForPeril(const EmeaReinsuranceStatementInput& in) const;
    double rateReserve(const EmeaReinsuranceStatementInput& in) const;
    double rateDiscountByRoute(const EmeaReinsuranceStatementInput& in) const;
    double rateDiscountForTerm(const EmeaReinsuranceStatementInput& in) const;
    double rateBrokerageByAge(const EmeaReinsuranceStatementInput& in) const;
    double rateCommissionForPeril(const EmeaReinsuranceStatementInput& in) const;
    double rateSurchargeByAge(const EmeaReinsuranceStatementInput& in) const;
    double rateReserveForTerm(const EmeaReinsuranceStatementInput& in) const;
    double rateDiscountByAge(const EmeaReinsuranceStatementInput& in) const;
    double rateBrokerageForTerm(const EmeaReinsuranceStatementInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
