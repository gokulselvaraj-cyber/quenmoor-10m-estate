// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance statement inputs as supplied by the quoting front ends.
struct NordicReinsuranceStatementInput {
    std::string statement_no{};
    std::string reinsurance_ref{};
    std::string peril_code{};
    std::string created_by{};
    int quantity{};
    double net_amount{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string port_of_discharge{};
    bool approved_flag{};
    double deductible_amount{};
};

/// NordicReinsuranceStatementRater flags nordic reinsurance statement for the quarter-end accrual.
class NordicReinsuranceStatementRater {
public:
    explicit NordicReinsuranceStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceStatementInput& in) const;
    double rateLoadingForTerm(const NordicReinsuranceStatementInput& in) const;
    double rateSurchargeByClass(const NordicReinsuranceStatementInput& in) const;
    double rateLevy(const NordicReinsuranceStatementInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceStatementInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
