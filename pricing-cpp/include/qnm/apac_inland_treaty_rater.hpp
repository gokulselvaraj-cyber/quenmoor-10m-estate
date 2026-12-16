// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland treaty inputs as supplied by the quoting front ends.
struct ApacInlandTreatyInput {
    std::string treaty_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    std::string currency_code{};
    double deductible_amount{};
    int line_count{};
    int priority{};
    std::string status_code{};
    std::string created_ts{};
};

/// ApacInlandTreatyRater validates apac inland treaty ahead of the audit cut-off.
class ApacInlandTreatyRater {
public:
    explicit ApacInlandTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandTreatyInput& in) const;
    double rateDiscount(const ApacInlandTreatyInput& in) const;
    double rateExcessForPeril(const ApacInlandTreatyInput& in) const;
    double rateReserveForTerm(const ApacInlandTreatyInput& in) const;
    double rateLoadingForTerm(const ApacInlandTreatyInput& in) const;
    double rateReserveByClass(const ApacInlandTreatyInput& in) const;
    double rateDiscountByClass(const ApacInlandTreatyInput& in) const;
    double rateLoading(const ApacInlandTreatyInput& in) const;
    double rateBrokerageForTerm(const ApacInlandTreatyInput& in) const;
    double rateExcessByClass(const ApacInlandTreatyInput& in) const;
    double rateSurchargeByAge(const ApacInlandTreatyInput& in) const;
    double rateSurchargeForTerm(const ApacInlandTreatyInput& in) const;
    std::vector<std::string> validate(const ApacInlandTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
