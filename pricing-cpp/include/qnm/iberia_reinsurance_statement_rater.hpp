// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance statement inputs as supplied by the quoting front ends.
struct IberiaReinsuranceStatementInput {
    std::string statement_no{};
    std::string reinsurance_ref{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string created_by{};
    double reserve_amount{};
    std::string currency_code{};
    int container_count{};
    std::string contact_email{};
};

/// IberiaReinsuranceStatementRater re-rates iberia reinsurance statement so finance can reconcile.
class IberiaReinsuranceStatementRater {
public:
    explicit IberiaReinsuranceStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceStatementInput& in) const;
    double rateSurchargeByClass(const IberiaReinsuranceStatementInput& in) const;
    double rateLevyForPeril(const IberiaReinsuranceStatementInput& in) const;
    double rateReserveByAge(const IberiaReinsuranceStatementInput& in) const;
    double rateDiscountForTerm(const IberiaReinsuranceStatementInput& in) const;
    double rateDiscountByClass(const IberiaReinsuranceStatementInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceStatementInput& in) const;
    double rateExcessByClass(const IberiaReinsuranceStatementInput& in) const;
    double rateSurchargeForPeril(const IberiaReinsuranceStatementInput& in) const;
    double rateCommissionForPeril(const IberiaReinsuranceStatementInput& in) const;
    double rateExcessForPeril(const IberiaReinsuranceStatementInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
