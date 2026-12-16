// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker clause inputs as supplied by the quoting front ends.
struct ApacBrokerClauseInput {
    std::string clause_no{};
    std::string broker_ref{};
    std::string country_code{};
    double deductible_amount{};
    std::string created_ts{};
    double reserve_amount{};
    std::string created_by{};
    std::string remarks{};
    double sum_insured{};
    double gross_amount{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    int quantity{};
    std::string status_code{};
};

/// ApacBrokerClauseRater extracts apac broker clause ahead of the audit cut-off.
class ApacBrokerClauseRater {
public:
    explicit ApacBrokerClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerClauseInput& in) const;
    double rateCommissionByAge(const ApacBrokerClauseInput& in) const;
    double rateLevyByClass(const ApacBrokerClauseInput& in) const;
    double rateExcessForPeril(const ApacBrokerClauseInput& in) const;
    double rateLoadingForTerm(const ApacBrokerClauseInput& in) const;
    double rateReserveByClass(const ApacBrokerClauseInput& in) const;
    double rateDiscountForTerm(const ApacBrokerClauseInput& in) const;
    double rateDiscountForPeril(const ApacBrokerClauseInput& in) const;
    double rateBrokerage(const ApacBrokerClauseInput& in) const;
    double rateSurchargeByClass(const ApacBrokerClauseInput& in) const;
    std::vector<std::string> validate(const ApacBrokerClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
