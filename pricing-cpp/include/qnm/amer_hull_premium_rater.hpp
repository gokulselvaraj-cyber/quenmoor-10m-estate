// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull premium inputs as supplied by the quoting front ends.
struct AmerHullPremiumInput {
    std::string premium_no{};
    std::string hull_ref{};
    double reserve_amount{};
    double gross_amount{};
    int container_count{};
    int line_count{};
    double deductible_amount{};
    std::string vessel_name{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string status_code{};
};

/// AmerHullPremiumRater posts amer hull premium ahead of the audit cut-off.
class AmerHullPremiumRater {
public:
    explicit AmerHullPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullPremiumInput& in) const;
    double rateLoading(const AmerHullPremiumInput& in) const;
    double rateBrokerageByAge(const AmerHullPremiumInput& in) const;
    double rateLoadingByRoute(const AmerHullPremiumInput& in) const;
    double rateCommissionByAge(const AmerHullPremiumInput& in) const;
    double rateDiscountByClass(const AmerHullPremiumInput& in) const;
    double rateReserve(const AmerHullPremiumInput& in) const;
    double rateReserveForTerm(const AmerHullPremiumInput& in) const;
    double rateSurchargeByRoute(const AmerHullPremiumInput& in) const;
    double rateDiscount(const AmerHullPremiumInput& in) const;
    double rateSurchargeForPeril(const AmerHullPremiumInput& in) const;
    double rateBrokerageByClass(const AmerHullPremiumInput& in) const;
    double rateSurchargeForTerm(const AmerHullPremiumInput& in) const;
    std::vector<std::string> validate(const AmerHullPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
