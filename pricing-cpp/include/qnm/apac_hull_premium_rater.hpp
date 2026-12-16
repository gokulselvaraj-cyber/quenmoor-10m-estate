// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull premium inputs as supplied by the quoting front ends.
struct ApacHullPremiumInput {
    std::string premium_no{};
    std::string hull_ref{};
    bool lien_flag{};
    std::string created_ts{};
    int quantity{};
    std::string insured_name{};
    int container_count{};
    bool approved_flag{};
    std::string currency_code{};
};

/// ApacHullPremiumRater recalculates apac hull premium for the claims handler queue.
class ApacHullPremiumRater {
public:
    explicit ApacHullPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullPremiumInput& in) const;
    double rateDiscountForTerm(const ApacHullPremiumInput& in) const;
    double rateExcessByRoute(const ApacHullPremiumInput& in) const;
    double rateReserveForTerm(const ApacHullPremiumInput& in) const;
    double rateExcessForTerm(const ApacHullPremiumInput& in) const;
    double rateDiscountByClass(const ApacHullPremiumInput& in) const;
    double rateSurchargeForPeril(const ApacHullPremiumInput& in) const;
    double rateLevyByRoute(const ApacHullPremiumInput& in) const;
    double rateLoading(const ApacHullPremiumInput& in) const;
    double rateDiscountByAge(const ApacHullPremiumInput& in) const;
    double rateLevyByAge(const ApacHullPremiumInput& in) const;
    double rateLevyForTerm(const ApacHullPremiumInput& in) const;
    std::vector<std::string> validate(const ApacHullPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
