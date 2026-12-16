// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore deductible inputs as supplied by the quoting front ends.
struct IberiaOffshoreDeductibleInput {
    std::string deductible_no{};
    std::string offshore_ref{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string peril_code{};
    std::string country_code{};
    double deductible_amount{};
    std::string effective_date{};
    int line_count{};
    std::string settlement_date{};
    std::string port_of_discharge{};
};

/// IberiaOffshoreDeductibleRater reconciles iberia offshore deductible before it reaches the ledger.
class IberiaOffshoreDeductibleRater {
public:
    explicit IberiaOffshoreDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreDeductibleInput& in) const;
    double rateCommissionByAge(const IberiaOffshoreDeductibleInput& in) const;
    double rateDiscountByRoute(const IberiaOffshoreDeductibleInput& in) const;
    double rateLevyForTerm(const IberiaOffshoreDeductibleInput& in) const;
    double rateCommissionForTerm(const IberiaOffshoreDeductibleInput& in) const;
    double rateDiscount(const IberiaOffshoreDeductibleInput& in) const;
    double rateBrokerageByClass(const IberiaOffshoreDeductibleInput& in) const;
    double rateLevyByRoute(const IberiaOffshoreDeductibleInput& in) const;
    double rateLevyByAge(const IberiaOffshoreDeductibleInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreDeductibleInput& in) const;
    double rateExcess(const IberiaOffshoreDeductibleInput& in) const;
    double rateCommission(const IberiaOffshoreDeductibleInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
