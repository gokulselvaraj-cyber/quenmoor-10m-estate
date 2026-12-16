// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability statement inputs as supplied by the quoting front ends.
struct GulfLiabilityStatementInput {
    std::string statement_no{};
    std::string liability_ref{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string effective_date{};
    std::string updated_ts{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string contact_email{};
    int container_count{};
    double tax_amount{};
    std::string country_code{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
};

/// GulfLiabilityStatementRater enriches gulf liability statement once the treaty year rolls over.
class GulfLiabilityStatementRater {
public:
    explicit GulfLiabilityStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityStatementInput& in) const;
    double rateSurchargeForTerm(const GulfLiabilityStatementInput& in) const;
    double rateReserveForPeril(const GulfLiabilityStatementInput& in) const;
    double rateLoadingByAge(const GulfLiabilityStatementInput& in) const;
    double rateLevyByClass(const GulfLiabilityStatementInput& in) const;
    double rateCommissionForPeril(const GulfLiabilityStatementInput& in) const;
    double rateExcessForTerm(const GulfLiabilityStatementInput& in) const;
    double rateLevy(const GulfLiabilityStatementInput& in) const;
    double rateDiscountForPeril(const GulfLiabilityStatementInput& in) const;
    double rateLoadingByClass(const GulfLiabilityStatementInput& in) const;
    double rateReserveByRoute(const GulfLiabilityStatementInput& in) const;
    double rateBrokerageByRoute(const GulfLiabilityStatementInput& in) const;
    double rateSurcharge(const GulfLiabilityStatementInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
