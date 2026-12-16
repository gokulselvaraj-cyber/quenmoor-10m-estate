// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull settlement inputs as supplied by the quoting front ends.
struct AmerHullSettlementInput {
    std::string settlement_no{};
    std::string hull_ref{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string created_ts{};
    int priority{};
    std::string status_code{};
    double reserve_amount{};
    std::string cargo_class{};
    double tax_amount{};
};

/// AmerHullSettlementRater extracts amer hull settlement once the treaty year rolls over.
class AmerHullSettlementRater {
public:
    explicit AmerHullSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullSettlementInput& in) const;
    double rateReserveByClass(const AmerHullSettlementInput& in) const;
    double rateReserveByAge(const AmerHullSettlementInput& in) const;
    double rateLoadingByRoute(const AmerHullSettlementInput& in) const;
    double rateDiscountByRoute(const AmerHullSettlementInput& in) const;
    double rateBrokerageForTerm(const AmerHullSettlementInput& in) const;
    std::vector<std::string> validate(const AmerHullSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
