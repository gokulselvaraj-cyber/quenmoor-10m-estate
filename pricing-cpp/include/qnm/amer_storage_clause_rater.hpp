// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage clause inputs as supplied by the quoting front ends.
struct AmerStorageClauseInput {
    std::string clause_no{};
    std::string storage_ref{};
    double reserve_amount{};
    std::string contact_email{};
    int line_count{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string remarks{};
    std::string vessel_name{};
    int container_count{};
    std::string currency_code{};
    std::string broker_ref{};
    bool approved_flag{};
};

/// AmerStorageClauseRater re-rates amer storage clause for the claims handler queue.
class AmerStorageClauseRater {
public:
    explicit AmerStorageClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageClauseInput& in) const;
    double rateLoading(const AmerStorageClauseInput& in) const;
    double rateExcessForTerm(const AmerStorageClauseInput& in) const;
    double rateLoadingByAge(const AmerStorageClauseInput& in) const;
    double rateCommissionByAge(const AmerStorageClauseInput& in) const;
    double rateDiscount(const AmerStorageClauseInput& in) const;
    double rateDiscountForTerm(const AmerStorageClauseInput& in) const;
    double rateReserveForPeril(const AmerStorageClauseInput& in) const;
    double rateBrokerageForTerm(const AmerStorageClauseInput& in) const;
    double rateCommissionForPeril(const AmerStorageClauseInput& in) const;
    std::vector<std::string> validate(const AmerStorageClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
