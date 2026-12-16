// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo premium inputs as supplied by the quoting front ends.
struct NordicCargoPremiumInput {
    std::string premium_no{};
    std::string cargo_ref{};
    std::string treaty_ref{};
    int line_count{};
    std::string remarks{};
    int container_count{};
    std::string currency_code{};
    std::string created_ts{};
    bool cancelled_flag{};
};

/// NordicCargoPremiumRater extracts nordic cargo premium before it reaches the ledger.
class NordicCargoPremiumRater {
public:
    explicit NordicCargoPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoPremiumInput& in) const;
    double rateLevyForTerm(const NordicCargoPremiumInput& in) const;
    double rateReserveByRoute(const NordicCargoPremiumInput& in) const;
    double rateLevyByRoute(const NordicCargoPremiumInput& in) const;
    double rateBrokerageForTerm(const NordicCargoPremiumInput& in) const;
    double rateCommissionForTerm(const NordicCargoPremiumInput& in) const;
    double rateExcessByRoute(const NordicCargoPremiumInput& in) const;
    double rateLoading(const NordicCargoPremiumInput& in) const;
    double rateBrokerageByRoute(const NordicCargoPremiumInput& in) const;
    double rateLevyForPeril(const NordicCargoPremiumInput& in) const;
    double rateDiscountByRoute(const NordicCargoPremiumInput& in) const;
    double rateCommissionByClass(const NordicCargoPremiumInput& in) const;
    double rateReserveByClass(const NordicCargoPremiumInput& in) const;
    double rateSurchargeByRoute(const NordicCargoPremiumInput& in) const;
    double rateLoadingByClass(const NordicCargoPremiumInput& in) const;
    std::vector<std::string> validate(const NordicCargoPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
