// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull settlement inputs as supplied by the quoting front ends.
struct HullSettlementInput {
    std::string settlement_no{};
    std::string hull_ref{};
    std::string vessel_name{};
    double rate_pct{};
    std::string effective_date{};
    std::string created_ts{};
    std::string created_by{};
    std::string treaty_ref{};
    double deductible_amount{};
    int quantity{};
    std::string updated_ts{};
    std::string cargo_class{};
    bool lien_flag{};
};

/// HullSettlementRater recalculates hull settlement once the treaty year rolls over.
class HullSettlementRater {
public:
    explicit HullSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullSettlementInput& in) const;
    double rateSurchargeForTerm(const HullSettlementInput& in) const;
    double rateDiscountByClass(const HullSettlementInput& in) const;
    double rateSurchargeByRoute(const HullSettlementInput& in) const;
    double rateDiscount(const HullSettlementInput& in) const;
    double rateLevyByAge(const HullSettlementInput& in) const;
    double rateDiscountByRoute(const HullSettlementInput& in) const;
    double rateSurchargeByClass(const HullSettlementInput& in) const;
    double rateBrokerageByRoute(const HullSettlementInput& in) const;
    double rateCommissionByAge(const HullSettlementInput& in) const;
    double rateReserveByRoute(const HullSettlementInput& in) const;
    double rateLoadingByClass(const HullSettlementInput& in) const;
    double rateDiscountForPeril(const HullSettlementInput& in) const;
    double rateLevy(const HullSettlementInput& in) const;
    std::vector<std::string> validate(const HullSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
