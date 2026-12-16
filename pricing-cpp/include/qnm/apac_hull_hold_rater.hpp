// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull hold inputs as supplied by the quoting front ends.
struct ApacHullHoldInput {
    std::string hold_no{};
    std::string hull_ref{};
    std::string voyage_ref{};
    double deductible_amount{};
    bool lien_flag{};
    double net_amount{};
    std::string treaty_ref{};
    double gross_amount{};
    double sum_insured{};
    std::string port_of_loading{};
    int container_count{};
    std::string country_code{};
    std::string surveyor_ref{};
};

/// ApacHullHoldRater validates apac hull hold so finance can reconcile.
class ApacHullHoldRater {
public:
    explicit ApacHullHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullHoldInput& in) const;
    double rateDiscountByRoute(const ApacHullHoldInput& in) const;
    double rateLoadingByAge(const ApacHullHoldInput& in) const;
    double rateExcessForTerm(const ApacHullHoldInput& in) const;
    double rateReserveForTerm(const ApacHullHoldInput& in) const;
    double rateCommission(const ApacHullHoldInput& in) const;
    double rateDiscountForPeril(const ApacHullHoldInput& in) const;
    double rateLevyForTerm(const ApacHullHoldInput& in) const;
    double rateLevyByClass(const ApacHullHoldInput& in) const;
    std::vector<std::string> validate(const ApacHullHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
