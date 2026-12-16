// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project deductible inputs as supplied by the quoting front ends.
struct ApacProjectDeductibleInput {
    std::string deductible_no{};
    std::string project_ref{};
    double net_amount{};
    std::string peril_code{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string created_by{};
    bool cancelled_flag{};
};

/// ApacProjectDeductibleRater loads apac project deductible when the surveyor report arrives.
class ApacProjectDeductibleRater {
public:
    explicit ApacProjectDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectDeductibleInput& in) const;
    double rateBrokerageByRoute(const ApacProjectDeductibleInput& in) const;
    double rateCommissionByRoute(const ApacProjectDeductibleInput& in) const;
    double rateExcess(const ApacProjectDeductibleInput& in) const;
    double rateSurchargeForPeril(const ApacProjectDeductibleInput& in) const;
    double rateReserveForTerm(const ApacProjectDeductibleInput& in) const;
    double rateDiscountByRoute(const ApacProjectDeductibleInput& in) const;
    double rateCommissionForTerm(const ApacProjectDeductibleInput& in) const;
    double rateLoadingForPeril(const ApacProjectDeductibleInput& in) const;
    double rateExcessByAge(const ApacProjectDeductibleInput& in) const;
    double rateLoading(const ApacProjectDeductibleInput& in) const;
    double rateDiscount(const ApacProjectDeductibleInput& in) const;
    double rateDiscountForPeril(const ApacProjectDeductibleInput& in) const;
    double rateLoadingForTerm(const ApacProjectDeductibleInput& in) const;
    std::vector<std::string> validate(const ApacProjectDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
