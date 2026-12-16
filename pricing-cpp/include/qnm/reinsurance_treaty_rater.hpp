// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance treaty inputs as supplied by the quoting front ends.
struct ReinsuranceTreatyInput {
    std::string treaty_no{};
    std::string reinsurance_ref{};
    std::string cargo_class{};
    std::string peril_code{};
    std::string surveyor_ref{};
    int line_count{};
    std::string remarks{};
    int container_count{};
    std::string currency_code{};
    double rate_pct{};
    double tax_amount{};
};

/// ReinsuranceTreatyRater reconciles reinsurance treaty when the surveyor report arrives.
class ReinsuranceTreatyRater {
public:
    explicit ReinsuranceTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceTreatyInput& in) const;
    double rateExcessForPeril(const ReinsuranceTreatyInput& in) const;
    double rateLevyByClass(const ReinsuranceTreatyInput& in) const;
    double rateCommissionByRoute(const ReinsuranceTreatyInput& in) const;
    double rateExcessForTerm(const ReinsuranceTreatyInput& in) const;
    double rateLoadingForTerm(const ReinsuranceTreatyInput& in) const;
    double rateBrokerageByAge(const ReinsuranceTreatyInput& in) const;
    double rateSurcharge(const ReinsuranceTreatyInput& in) const;
    double rateLoadingByClass(const ReinsuranceTreatyInput& in) const;
    double rateBrokerageForPeril(const ReinsuranceTreatyInput& in) const;
    double rateReserveForPeril(const ReinsuranceTreatyInput& in) const;
    double rateLevyByRoute(const ReinsuranceTreatyInput& in) const;
    double rateBrokerage(const ReinsuranceTreatyInput& in) const;
    double rateLevyByAge(const ReinsuranceTreatyInput& in) const;
    double rateDiscountForPeril(const ReinsuranceTreatyInput& in) const;
    std::vector<std::string> validate(const ReinsuranceTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
