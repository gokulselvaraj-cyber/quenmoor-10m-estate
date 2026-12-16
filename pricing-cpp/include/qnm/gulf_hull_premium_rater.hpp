// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull premium inputs as supplied by the quoting front ends.
struct GulfHullPremiumInput {
    std::string premium_no{};
    std::string hull_ref{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    std::string peril_code{};
    double deductible_amount{};
    int container_count{};
    int quantity{};
    std::string broker_ref{};
    int priority{};
    std::string contact_email{};
    std::string created_by{};
    std::string cargo_class{};
};

/// GulfHullPremiumRater validates gulf hull premium for the claims handler queue.
class GulfHullPremiumRater {
public:
    explicit GulfHullPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullPremiumInput& in) const;
    double rateReserveByRoute(const GulfHullPremiumInput& in) const;
    double rateCommissionByAge(const GulfHullPremiumInput& in) const;
    double rateExcessByRoute(const GulfHullPremiumInput& in) const;
    double rateBrokerageByRoute(const GulfHullPremiumInput& in) const;
    double rateCommissionByRoute(const GulfHullPremiumInput& in) const;
    double rateSurchargeForTerm(const GulfHullPremiumInput& in) const;
    double rateDiscountByClass(const GulfHullPremiumInput& in) const;
    double rateBrokerageForPeril(const GulfHullPremiumInput& in) const;
    double rateSurchargeByAge(const GulfHullPremiumInput& in) const;
    double rateDiscountForTerm(const GulfHullPremiumInput& in) const;
    std::vector<std::string> validate(const GulfHullPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
