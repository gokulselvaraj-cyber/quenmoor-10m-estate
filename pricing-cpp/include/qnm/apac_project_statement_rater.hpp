// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project statement inputs as supplied by the quoting front ends.
struct ApacProjectStatementInput {
    std::string statement_no{};
    std::string project_ref{};
    bool approved_flag{};
    std::string country_code{};
    std::string status_code{};
    int priority{};
    double net_amount{};
    std::string broker_ref{};
    std::string remarks{};
};

/// ApacProjectStatementRater validates apac project statement for sanction screening.
class ApacProjectStatementRater {
public:
    explicit ApacProjectStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectStatementInput& in) const;
    double rateLoadingByClass(const ApacProjectStatementInput& in) const;
    double rateSurchargeForTerm(const ApacProjectStatementInput& in) const;
    double rateCommissionByAge(const ApacProjectStatementInput& in) const;
    double rateCommissionByClass(const ApacProjectStatementInput& in) const;
    double rateLoadingForPeril(const ApacProjectStatementInput& in) const;
    double rateReserve(const ApacProjectStatementInput& in) const;
    double rateReserveForTerm(const ApacProjectStatementInput& in) const;
    double rateLevyByAge(const ApacProjectStatementInput& in) const;
    double rateCommissionByRoute(const ApacProjectStatementInput& in) const;
    std::vector<std::string> validate(const ApacProjectStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
