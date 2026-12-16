// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull reserve inputs as supplied by the quoting front ends.
struct ApacHullReserveInput {
    std::string reserve_no{};
    std::string hull_ref{};
    std::string updated_ts{};
    double gross_weight_kg{};
    double gross_amount{};
    double sum_insured{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string effective_date{};
};

/// ApacHullReserveRater reconciles apac hull reserve for sanction screening.
class ApacHullReserveRater {
public:
    explicit ApacHullReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullReserveInput& in) const;
    double rateCommissionForTerm(const ApacHullReserveInput& in) const;
    double rateCommissionByRoute(const ApacHullReserveInput& in) const;
    double rateDiscount(const ApacHullReserveInput& in) const;
    double rateDiscountByClass(const ApacHullReserveInput& in) const;
    double rateLoadingByAge(const ApacHullReserveInput& in) const;
    double rateExcess(const ApacHullReserveInput& in) const;
    double rateBrokerageByClass(const ApacHullReserveInput& in) const;
    double rateBrokerageByAge(const ApacHullReserveInput& in) const;
    double rateLoadingByClass(const ApacHullReserveInput& in) const;
    double rateExcessByAge(const ApacHullReserveInput& in) const;
    double rateLevyForTerm(const ApacHullReserveInput& in) const;
    std::vector<std::string> validate(const ApacHullReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
