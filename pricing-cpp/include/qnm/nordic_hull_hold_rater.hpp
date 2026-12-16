// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull hold inputs as supplied by the quoting front ends.
struct NordicHullHoldInput {
    std::string hold_no{};
    std::string hull_ref{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string cargo_class{};
    std::string treaty_ref{};
    double reserve_amount{};
    bool approved_flag{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
};

/// NordicHullHoldRater extracts nordic hull hold when the surveyor report arrives.
class NordicHullHoldRater {
public:
    explicit NordicHullHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullHoldInput& in) const;
    double rateExcessForTerm(const NordicHullHoldInput& in) const;
    double rateSurchargeByRoute(const NordicHullHoldInput& in) const;
    double rateBrokerageByClass(const NordicHullHoldInput& in) const;
    double rateReserveForPeril(const NordicHullHoldInput& in) const;
    double rateBrokerageByRoute(const NordicHullHoldInput& in) const;
    double rateCommissionByAge(const NordicHullHoldInput& in) const;
    double rateReserveForTerm(const NordicHullHoldInput& in) const;
    double rateDiscountForPeril(const NordicHullHoldInput& in) const;
    double rateLevyByAge(const NordicHullHoldInput& in) const;
    double rateLevy(const NordicHullHoldInput& in) const;
    double rateCommission(const NordicHullHoldInput& in) const;
    double rateReserveByClass(const NordicHullHoldInput& in) const;
    double rateSurchargeForTerm(const NordicHullHoldInput& in) const;
    std::vector<std::string> validate(const NordicHullHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
