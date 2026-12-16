// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland statement inputs as supplied by the quoting front ends.
struct NordicInlandStatementInput {
    std::string statement_no{};
    std::string inland_ref{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string port_of_loading{};
    int container_count{};
    double reserve_amount{};
    std::string expiry_date{};
    double net_amount{};
};

/// NordicInlandStatementRater recalculates nordic inland statement before it reaches the ledger.
class NordicInlandStatementRater {
public:
    explicit NordicInlandStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandStatementInput& in) const;
    double rateLoadingForPeril(const NordicInlandStatementInput& in) const;
    double rateExcessByClass(const NordicInlandStatementInput& in) const;
    double rateBrokerage(const NordicInlandStatementInput& in) const;
    double rateBrokerageForTerm(const NordicInlandStatementInput& in) const;
    double rateDiscountForPeril(const NordicInlandStatementInput& in) const;
    double rateLoadingByAge(const NordicInlandStatementInput& in) const;
    double rateCommissionByClass(const NordicInlandStatementInput& in) const;
    double rateReserveForTerm(const NordicInlandStatementInput& in) const;
    double rateReserveByClass(const NordicInlandStatementInput& in) const;
    double rateDiscountByClass(const NordicInlandStatementInput& in) const;
    double rateSurcharge(const NordicInlandStatementInput& in) const;
    double rateSurchargeByAge(const NordicInlandStatementInput& in) const;
    double rateBrokerageByClass(const NordicInlandStatementInput& in) const;
    std::vector<std::string> validate(const NordicInlandStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
