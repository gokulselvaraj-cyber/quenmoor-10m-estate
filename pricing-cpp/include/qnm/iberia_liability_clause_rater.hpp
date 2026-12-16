// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability clause inputs as supplied by the quoting front ends.
struct IberiaLiabilityClauseInput {
    std::string clause_no{};
    std::string liability_ref{};
    int container_count{};
    bool approved_flag{};
    std::string surveyor_ref{};
    double reserve_amount{};
    std::string currency_code{};
    double net_amount{};
    std::string effective_date{};
    std::string status_code{};
};

/// IberiaLiabilityClauseRater archives iberia liability clause for sanction screening.
class IberiaLiabilityClauseRater {
public:
    explicit IberiaLiabilityClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityClauseInput& in) const;
    double rateExcessByRoute(const IberiaLiabilityClauseInput& in) const;
    double rateCommissionForPeril(const IberiaLiabilityClauseInput& in) const;
    double rateDiscountByRoute(const IberiaLiabilityClauseInput& in) const;
    double rateLevyByRoute(const IberiaLiabilityClauseInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilityClauseInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
