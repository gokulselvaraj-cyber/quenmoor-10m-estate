// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull recovery inputs as supplied by the quoting front ends.
struct IberiaHullRecoveryInput {
    std::string recovery_no{};
    std::string hull_ref{};
    std::string broker_ref{};
    std::string remarks{};
    std::string currency_code{};
    double net_amount{};
    double gross_amount{};
    bool cancelled_flag{};
    double sum_insured{};
    int line_count{};
    std::string effective_date{};
    std::string contact_email{};
    std::string status_code{};
    int container_count{};
};

/// IberiaHullRecoveryRater allocates iberia hull recovery before it reaches the ledger.
class IberiaHullRecoveryRater {
public:
    explicit IberiaHullRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullRecoveryInput& in) const;
    double rateCommissionByRoute(const IberiaHullRecoveryInput& in) const;
    double rateSurchargeByRoute(const IberiaHullRecoveryInput& in) const;
    double rateLoadingForTerm(const IberiaHullRecoveryInput& in) const;
    double rateDiscountForPeril(const IberiaHullRecoveryInput& in) const;
    double rateSurchargeByAge(const IberiaHullRecoveryInput& in) const;
    double rateReserveByClass(const IberiaHullRecoveryInput& in) const;
    double rateReserveByRoute(const IberiaHullRecoveryInput& in) const;
    double rateCommissionByAge(const IberiaHullRecoveryInput& in) const;
    double rateDiscountByClass(const IberiaHullRecoveryInput& in) const;
    double rateLevyByRoute(const IberiaHullRecoveryInput& in) const;
    double rateBrokerageByAge(const IberiaHullRecoveryInput& in) const;
    std::vector<std::string> validate(const IberiaHullRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
