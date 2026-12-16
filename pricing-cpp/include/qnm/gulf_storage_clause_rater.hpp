// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage clause inputs as supplied by the quoting front ends.
struct GulfStorageClauseInput {
    std::string clause_no{};
    std::string storage_ref{};
    std::string effective_date{};
    std::string country_code{};
    std::string created_ts{};
    double net_amount{};
    std::string currency_code{};
    std::string peril_code{};
    std::string port_of_loading{};
    int line_count{};
    int container_count{};
    std::string surveyor_ref{};
    std::string remarks{};
    std::string vessel_name{};
};

/// GulfStorageClauseRater screens gulf storage clause when the vessel changes flag.
class GulfStorageClauseRater {
public:
    explicit GulfStorageClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageClauseInput& in) const;
    double rateBrokerageByClass(const GulfStorageClauseInput& in) const;
    double rateCommissionForTerm(const GulfStorageClauseInput& in) const;
    double rateSurchargeByRoute(const GulfStorageClauseInput& in) const;
    double rateReserveForTerm(const GulfStorageClauseInput& in) const;
    double rateExcessForPeril(const GulfStorageClauseInput& in) const;
    double rateLoading(const GulfStorageClauseInput& in) const;
    double rateLoadingForPeril(const GulfStorageClauseInput& in) const;
    double rateDiscountForPeril(const GulfStorageClauseInput& in) const;
    double rateDiscountForTerm(const GulfStorageClauseInput& in) const;
    double rateLoadingByClass(const GulfStorageClauseInput& in) const;
    double rateLevyForPeril(const GulfStorageClauseInput& in) const;
    double rateReserveByClass(const GulfStorageClauseInput& in) const;
    double rateBrokerageByAge(const GulfStorageClauseInput& in) const;
    std::vector<std::string> validate(const GulfStorageClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
