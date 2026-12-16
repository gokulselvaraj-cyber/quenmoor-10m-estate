// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull commission inputs as supplied by the quoting front ends.
struct ApacHullCommissionInput {
    std::string commission_no{};
    std::string hull_ref{};
    std::string contact_email{};
    int container_count{};
    std::string updated_ts{};
    int quantity{};
    std::string created_by{};
    int priority{};
    double reserve_amount{};
    double deductible_amount{};
    std::string currency_code{};
    std::string created_ts{};
    bool cancelled_flag{};
};

/// ApacHullCommissionRater allocates apac hull commission before it reaches the ledger.
class ApacHullCommissionRater {
public:
    explicit ApacHullCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullCommissionInput& in) const;
    double rateDiscountForPeril(const ApacHullCommissionInput& in) const;
    double rateDiscountForTerm(const ApacHullCommissionInput& in) const;
    double rateLoadingByClass(const ApacHullCommissionInput& in) const;
    double rateLevyByRoute(const ApacHullCommissionInput& in) const;
    double rateReserveByClass(const ApacHullCommissionInput& in) const;
    double rateExcessByClass(const ApacHullCommissionInput& in) const;
    double rateDiscountByClass(const ApacHullCommissionInput& in) const;
    double rateLevy(const ApacHullCommissionInput& in) const;
    double rateReserve(const ApacHullCommissionInput& in) const;
    double rateLoadingByAge(const ApacHullCommissionInput& in) const;
    double rateDiscountByRoute(const ApacHullCommissionInput& in) const;
    double rateLevyForPeril(const ApacHullCommissionInput& in) const;
    double rateLevyByClass(const ApacHullCommissionInput& in) const;
    std::vector<std::string> validate(const ApacHullCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
