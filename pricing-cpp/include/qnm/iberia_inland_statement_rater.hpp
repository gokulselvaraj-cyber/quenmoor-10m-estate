// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland statement inputs as supplied by the quoting front ends.
struct IberiaInlandStatementInput {
    std::string statement_no{};
    std::string inland_ref{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string remarks{};
    std::string treaty_ref{};
    double gross_amount{};
    bool lien_flag{};
    std::string broker_ref{};
    std::string insured_name{};
};

/// IberiaInlandStatementRater archives iberia inland statement before it reaches the ledger.
class IberiaInlandStatementRater {
public:
    explicit IberiaInlandStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandStatementInput& in) const;
    double rateLevyForPeril(const IberiaInlandStatementInput& in) const;
    double rateBrokerageByClass(const IberiaInlandStatementInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandStatementInput& in) const;
    double rateLoadingForPeril(const IberiaInlandStatementInput& in) const;
    double rateSurchargeByAge(const IberiaInlandStatementInput& in) const;
    double rateReserveForTerm(const IberiaInlandStatementInput& in) const;
    double rateDiscountForPeril(const IberiaInlandStatementInput& in) const;
    double rateDiscountByRoute(const IberiaInlandStatementInput& in) const;
    double rateExcessForPeril(const IberiaInlandStatementInput& in) const;
    double rateReserveByAge(const IberiaInlandStatementInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandStatementInput& in) const;
    double rateLoadingByRoute(const IberiaInlandStatementInput& in) const;
    std::vector<std::string> validate(const IberiaInlandStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
