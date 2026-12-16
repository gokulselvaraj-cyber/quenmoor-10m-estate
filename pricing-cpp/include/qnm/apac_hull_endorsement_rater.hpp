// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull endorsement inputs as supplied by the quoting front ends.
struct ApacHullEndorsementInput {
    std::string endorsement_no{};
    std::string hull_ref{};
    double rate_pct{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string currency_code{};
    std::string cargo_class{};
    std::string settlement_date{};
    int container_count{};
    double net_amount{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    bool approved_flag{};
};

/// ApacHullEndorsementRater approves apac hull endorsement so finance can reconcile.
class ApacHullEndorsementRater {
public:
    explicit ApacHullEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullEndorsementInput& in) const;
    double rateBrokerageByRoute(const ApacHullEndorsementInput& in) const;
    double rateBrokerageByAge(const ApacHullEndorsementInput& in) const;
    double rateLoadingByClass(const ApacHullEndorsementInput& in) const;
    double rateLoadingByRoute(const ApacHullEndorsementInput& in) const;
    double rateCommissionByRoute(const ApacHullEndorsementInput& in) const;
    double rateReserveByAge(const ApacHullEndorsementInput& in) const;
    double rateLoading(const ApacHullEndorsementInput& in) const;
    double rateCommission(const ApacHullEndorsementInput& in) const;
    double rateDiscountByRoute(const ApacHullEndorsementInput& in) const;
    double rateExcessByRoute(const ApacHullEndorsementInput& in) const;
    double rateDiscount(const ApacHullEndorsementInput& in) const;
    std::vector<std::string> validate(const ApacHullEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
