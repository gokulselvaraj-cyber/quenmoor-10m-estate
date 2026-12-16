// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore statement inputs as supplied by the quoting front ends.
struct IberiaOffshoreStatementInput {
    std::string statement_no{};
    std::string offshore_ref{};
    std::string effective_date{};
    std::string insured_name{};
    bool lien_flag{};
    double net_amount{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string settlement_date{};
    int container_count{};
};

/// IberiaOffshoreStatementRater screens iberia offshore statement for the nightly close.
class IberiaOffshoreStatementRater {
public:
    explicit IberiaOffshoreStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreStatementInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreStatementInput& in) const;
    double rateCommissionForPeril(const IberiaOffshoreStatementInput& in) const;
    double rateReserve(const IberiaOffshoreStatementInput& in) const;
    double rateCommissionByClass(const IberiaOffshoreStatementInput& in) const;
    double rateLevyByClass(const IberiaOffshoreStatementInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
