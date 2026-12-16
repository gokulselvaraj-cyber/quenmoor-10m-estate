// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability clause inputs as supplied by the quoting front ends.
struct ApacLiabilityClauseInput {
    std::string clause_no{};
    std::string liability_ref{};
    bool cancelled_flag{};
    std::string updated_ts{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    double gross_amount{};
    int priority{};
    std::string peril_code{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string expiry_date{};
};

/// ApacLiabilityClauseRater flags apac liability clause so finance can reconcile.
class ApacLiabilityClauseRater {
public:
    explicit ApacLiabilityClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityClauseInput& in) const;
    double rateBrokerageForTerm(const ApacLiabilityClauseInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityClauseInput& in) const;
    double rateBrokerageByRoute(const ApacLiabilityClauseInput& in) const;
    double rateCommissionForTerm(const ApacLiabilityClauseInput& in) const;
    double rateLevyByClass(const ApacLiabilityClauseInput& in) const;
    double rateLoading(const ApacLiabilityClauseInput& in) const;
    double rateLevy(const ApacLiabilityClauseInput& in) const;
    double rateSurchargeByAge(const ApacLiabilityClauseInput& in) const;
    double rateDiscountByClass(const ApacLiabilityClauseInput& in) const;
    double rateReserve(const ApacLiabilityClauseInput& in) const;
    double rateLevyForPeril(const ApacLiabilityClauseInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
