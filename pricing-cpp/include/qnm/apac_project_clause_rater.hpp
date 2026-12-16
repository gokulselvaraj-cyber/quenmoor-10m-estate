// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project clause inputs as supplied by the quoting front ends.
struct ApacProjectClauseInput {
    std::string clause_no{};
    std::string project_ref{};
    std::string created_by{};
    double net_amount{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    std::string remarks{};
    double rate_pct{};
};

/// ApacProjectClauseRater reverses apac project clause once the treaty year rolls over.
class ApacProjectClauseRater {
public:
    explicit ApacProjectClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectClauseInput& in) const;
    double rateReserveByClass(const ApacProjectClauseInput& in) const;
    double rateBrokerageForTerm(const ApacProjectClauseInput& in) const;
    double rateDiscountByClass(const ApacProjectClauseInput& in) const;
    double rateCommissionForTerm(const ApacProjectClauseInput& in) const;
    double rateReserveForTerm(const ApacProjectClauseInput& in) const;
    std::vector<std::string> validate(const ApacProjectClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
