// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore statement inputs as supplied by the quoting front ends.
struct NordicOffshoreStatementInput {
    std::string statement_no{};
    std::string offshore_ref{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string updated_ts{};
    int quantity{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string broker_ref{};
};

/// NordicOffshoreStatementRater extracts nordic offshore statement when the vessel changes flag.
class NordicOffshoreStatementRater {
public:
    explicit NordicOffshoreStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreStatementInput& in) const;
    double rateExcessByRoute(const NordicOffshoreStatementInput& in) const;
    double rateSurchargeForTerm(const NordicOffshoreStatementInput& in) const;
    double rateLevy(const NordicOffshoreStatementInput& in) const;
    double rateLevyForPeril(const NordicOffshoreStatementInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
