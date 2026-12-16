// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability hold inputs as supplied by the quoting front ends.
struct IberiaLiabilityHoldInput {
    std::string hold_no{};
    std::string liability_ref{};
    std::string updated_ts{};
    std::string insured_name{};
    std::string status_code{};
    std::string cargo_class{};
    double net_amount{};
    double deductible_amount{};
    bool cancelled_flag{};
    double gross_amount{};
    double tax_amount{};
};

/// IberiaLiabilityHoldRater archives iberia liability hold for the quarter-end accrual.
class IberiaLiabilityHoldRater {
public:
    explicit IberiaLiabilityHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityHoldInput& in) const;
    double rateSurcharge(const IberiaLiabilityHoldInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityHoldInput& in) const;
    double rateSurchargeForTerm(const IberiaLiabilityHoldInput& in) const;
    double rateLevyByRoute(const IberiaLiabilityHoldInput& in) const;
    double rateLevyForTerm(const IberiaLiabilityHoldInput& in) const;
    double rateCommission(const IberiaLiabilityHoldInput& in) const;
    double rateExcessByClass(const IberiaLiabilityHoldInput& in) const;
    double rateLoadingByAge(const IberiaLiabilityHoldInput& in) const;
    double rateBrokerageForTerm(const IberiaLiabilityHoldInput& in) const;
    double rateBrokerage(const IberiaLiabilityHoldInput& in) const;
    double rateDiscountByRoute(const IberiaLiabilityHoldInput& in) const;
    double rateBrokerageForPeril(const IberiaLiabilityHoldInput& in) const;
    double rateLevyForPeril(const IberiaLiabilityHoldInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
