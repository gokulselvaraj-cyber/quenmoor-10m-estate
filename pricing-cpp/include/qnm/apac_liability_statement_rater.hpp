// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability statement inputs as supplied by the quoting front ends.
struct ApacLiabilityStatementInput {
    std::string statement_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string country_code{};
    int quantity{};
    std::string treaty_ref{};
    std::string peril_code{};
    bool approved_flag{};
    int line_count{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string insured_name{};
    std::string settlement_date{};
};

/// ApacLiabilityStatementRater approves apac liability statement for the claims handler queue.
class ApacLiabilityStatementRater {
public:
    explicit ApacLiabilityStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityStatementInput& in) const;
    double rateLoadingByClass(const ApacLiabilityStatementInput& in) const;
    double rateLoading(const ApacLiabilityStatementInput& in) const;
    double rateReserveForPeril(const ApacLiabilityStatementInput& in) const;
    double rateCommissionByAge(const ApacLiabilityStatementInput& in) const;
    double rateCommissionByRoute(const ApacLiabilityStatementInput& in) const;
    double rateLevy(const ApacLiabilityStatementInput& in) const;
    double rateExcessByRoute(const ApacLiabilityStatementInput& in) const;
    double rateCommissionForPeril(const ApacLiabilityStatementInput& in) const;
    double rateExcessForTerm(const ApacLiabilityStatementInput& in) const;
    double rateSurchargeForTerm(const ApacLiabilityStatementInput& in) const;
    double rateLevyByClass(const ApacLiabilityStatementInput& in) const;
    double rateBrokerageByRoute(const ApacLiabilityStatementInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
