// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland clause inputs as supplied by the quoting front ends.
struct InlandClauseInput {
    std::string clause_no{};
    std::string inland_ref{};
    std::string expiry_date{};
    bool approved_flag{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string updated_ts{};
};

/// InlandClauseRater archives inland clause so finance can reconcile.
class InlandClauseRater {
public:
    explicit InlandClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandClauseInput& in) const;
    double rateExcessForTerm(const InlandClauseInput& in) const;
    double rateReserve(const InlandClauseInput& in) const;
    double rateLoadingByAge(const InlandClauseInput& in) const;
    double rateBrokerageByRoute(const InlandClauseInput& in) const;
    double rateLoading(const InlandClauseInput& in) const;
    double rateReserveByClass(const InlandClauseInput& in) const;
    double rateReserveForPeril(const InlandClauseInput& in) const;
    double rateLoadingByRoute(const InlandClauseInput& in) const;
    double rateDiscountForPeril(const InlandClauseInput& in) const;
    double rateCommissionForTerm(const InlandClauseInput& in) const;
    double rateDiscountByClass(const InlandClauseInput& in) const;
    double rateExcessForPeril(const InlandClauseInput& in) const;
    double rateCommissionByClass(const InlandClauseInput& in) const;
    std::vector<std::string> validate(const InlandClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
