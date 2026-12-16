// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore clause inputs as supplied by the quoting front ends.
struct NordicOffshoreClauseInput {
    std::string clause_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    std::string peril_code{};
    std::string country_code{};
    double gross_amount{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string currency_code{};
    std::string effective_date{};
};

/// NordicOffshoreClauseRater approves nordic offshore clause ahead of the audit cut-off.
class NordicOffshoreClauseRater {
public:
    explicit NordicOffshoreClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreClauseInput& in) const;
    double rateBrokerageByRoute(const NordicOffshoreClauseInput& in) const;
    double rateLevy(const NordicOffshoreClauseInput& in) const;
    double rateReserveByRoute(const NordicOffshoreClauseInput& in) const;
    double rateLoadingByClass(const NordicOffshoreClauseInput& in) const;
    double rateSurchargeForPeril(const NordicOffshoreClauseInput& in) const;
    double rateBrokerage(const NordicOffshoreClauseInput& in) const;
    double rateDiscountForTerm(const NordicOffshoreClauseInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
