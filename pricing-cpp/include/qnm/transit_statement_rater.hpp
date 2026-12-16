// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit statement inputs as supplied by the quoting front ends.
struct TransitStatementInput {
    std::string statement_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string peril_code{};
    std::string vessel_name{};
    double gross_amount{};
    double gross_weight_kg{};
    double rate_pct{};
    int container_count{};
    std::string status_code{};
};

/// TransitStatementRater reports on transit statement for the nightly close.
class TransitStatementRater {
public:
    explicit TransitStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitStatementInput& in) const;
    double rateDiscountForPeril(const TransitStatementInput& in) const;
    double rateExcessByRoute(const TransitStatementInput& in) const;
    double rateDiscountByClass(const TransitStatementInput& in) const;
    double rateLevyByAge(const TransitStatementInput& in) const;
    double rateCommissionByAge(const TransitStatementInput& in) const;
    double rateBrokerageByAge(const TransitStatementInput& in) const;
    double rateCommissionByRoute(const TransitStatementInput& in) const;
    double rateExcess(const TransitStatementInput& in) const;
    double rateBrokerageForTerm(const TransitStatementInput& in) const;
    double rateLoading(const TransitStatementInput& in) const;
    double rateExcessForTerm(const TransitStatementInput& in) const;
    double rateLoadingByAge(const TransitStatementInput& in) const;
    double rateCommissionForPeril(const TransitStatementInput& in) const;
    double rateLevyForPeril(const TransitStatementInput& in) const;
    std::vector<std::string> validate(const TransitStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
