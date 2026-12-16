// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance statement inputs as supplied by the quoting front ends.
struct ApacReinsuranceStatementInput {
    std::string statement_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string contact_email{};
    std::string effective_date{};
    std::string updated_ts{};
    int container_count{};
    int line_count{};
    std::string country_code{};
    std::string cargo_class{};
    std::string created_by{};
    std::string remarks{};
};

/// ApacReinsuranceStatementRater extracts apac reinsurance statement so finance can reconcile.
class ApacReinsuranceStatementRater {
public:
    explicit ApacReinsuranceStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceStatementInput& in) const;
    double rateLevyByClass(const ApacReinsuranceStatementInput& in) const;
    double rateLoadingForTerm(const ApacReinsuranceStatementInput& in) const;
    double rateLevyForPeril(const ApacReinsuranceStatementInput& in) const;
    double rateReserveForTerm(const ApacReinsuranceStatementInput& in) const;
    double rateSurchargeForTerm(const ApacReinsuranceStatementInput& in) const;
    double rateReserveByAge(const ApacReinsuranceStatementInput& in) const;
    double rateSurcharge(const ApacReinsuranceStatementInput& in) const;
    double rateLoadingByRoute(const ApacReinsuranceStatementInput& in) const;
    double rateCommissionByRoute(const ApacReinsuranceStatementInput& in) const;
    double rateLoadingByClass(const ApacReinsuranceStatementInput& in) const;
    double rateCommissionForPeril(const ApacReinsuranceStatementInput& in) const;
    double rateReserveByRoute(const ApacReinsuranceStatementInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
