// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance clause inputs as supplied by the quoting front ends.
struct EmeaReinsuranceClauseInput {
    std::string clause_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    std::string remarks{};
    std::string peril_code{};
    std::string settlement_date{};
    std::string port_of_loading{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string vessel_name{};
    bool lien_flag{};
};

/// EmeaReinsuranceClauseRater reports on emea reinsurance clause for the quarter-end accrual.
class EmeaReinsuranceClauseRater {
public:
    explicit EmeaReinsuranceClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceClauseInput& in) const;
    double rateBrokerageByAge(const EmeaReinsuranceClauseInput& in) const;
    double rateDiscountByClass(const EmeaReinsuranceClauseInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceClauseInput& in) const;
    double rateCommissionForPeril(const EmeaReinsuranceClauseInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
