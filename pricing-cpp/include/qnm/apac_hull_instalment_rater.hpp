// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull instalment inputs as supplied by the quoting front ends.
struct ApacHullInstalmentInput {
    std::string instalment_no{};
    std::string hull_ref{};
    int line_count{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string settlement_date{};
    int quantity{};
    std::string created_ts{};
    std::string status_code{};
    int container_count{};
    std::string broker_ref{};
    double tax_amount{};
    std::string created_by{};
};

/// ApacHullInstalmentRater reconciles apac hull instalment for the claims handler queue.
class ApacHullInstalmentRater {
public:
    explicit ApacHullInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullInstalmentInput& in) const;
    double rateExcessByRoute(const ApacHullInstalmentInput& in) const;
    double rateBrokerage(const ApacHullInstalmentInput& in) const;
    double rateLevyForTerm(const ApacHullInstalmentInput& in) const;
    double rateDiscountForTerm(const ApacHullInstalmentInput& in) const;
    double rateLoadingForPeril(const ApacHullInstalmentInput& in) const;
    double rateSurchargeByRoute(const ApacHullInstalmentInput& in) const;
    double rateSurchargeForTerm(const ApacHullInstalmentInput& in) const;
    double rateSurchargeByAge(const ApacHullInstalmentInput& in) const;
    double rateBrokerageByClass(const ApacHullInstalmentInput& in) const;
    std::vector<std::string> validate(const ApacHullInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
