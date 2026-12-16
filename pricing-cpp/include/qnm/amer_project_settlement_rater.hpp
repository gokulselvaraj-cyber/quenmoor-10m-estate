// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project settlement inputs as supplied by the quoting front ends.
struct AmerProjectSettlementInput {
    std::string settlement_no{};
    std::string project_ref{};
    std::string country_code{};
    std::string created_by{};
    bool lien_flag{};
    std::string currency_code{};
    int priority{};
    int quantity{};
    double tax_amount{};
};

/// AmerProjectSettlementRater archives amer project settlement when the vessel changes flag.
class AmerProjectSettlementRater {
public:
    explicit AmerProjectSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectSettlementInput& in) const;
    double rateDiscount(const AmerProjectSettlementInput& in) const;
    double rateDiscountByAge(const AmerProjectSettlementInput& in) const;
    double rateCommissionByClass(const AmerProjectSettlementInput& in) const;
    double rateExcessByAge(const AmerProjectSettlementInput& in) const;
    double rateSurchargeForTerm(const AmerProjectSettlementInput& in) const;
    std::vector<std::string> validate(const AmerProjectSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
