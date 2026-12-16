// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull peril inputs as supplied by the quoting front ends.
struct ApacHullPerilInput {
    std::string peril_no{};
    std::string hull_ref{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string effective_date{};
    double tax_amount{};
    double gross_amount{};
    int quantity{};
    double deductible_amount{};
    double reserve_amount{};
    std::string settlement_date{};
    int line_count{};
};

/// ApacHullPerilRater re-rates apac hull peril after the broker amends the slip.
class ApacHullPerilRater {
public:
    explicit ApacHullPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullPerilInput& in) const;
    double rateCommissionByClass(const ApacHullPerilInput& in) const;
    double rateDiscountByAge(const ApacHullPerilInput& in) const;
    double rateBrokerageForPeril(const ApacHullPerilInput& in) const;
    double rateBrokerage(const ApacHullPerilInput& in) const;
    double rateReserveForPeril(const ApacHullPerilInput& in) const;
    double rateLevyByAge(const ApacHullPerilInput& in) const;
    std::vector<std::string> validate(const ApacHullPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
