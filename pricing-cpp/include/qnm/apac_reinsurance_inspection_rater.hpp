// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance inspection inputs as supplied by the quoting front ends.
struct ApacReinsuranceInspectionInput {
    std::string inspection_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    double rate_pct{};
    double reserve_amount{};
    int quantity{};
    std::string contact_email{};
    std::string broker_ref{};
    int priority{};
};

/// ApacReinsuranceInspectionRater reverses apac reinsurance inspection once the treaty year rolls over.
class ApacReinsuranceInspectionRater {
public:
    explicit ApacReinsuranceInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceInspectionInput& in) const;
    double rateDiscountForTerm(const ApacReinsuranceInspectionInput& in) const;
    double rateDiscountByAge(const ApacReinsuranceInspectionInput& in) const;
    double rateBrokerageByRoute(const ApacReinsuranceInspectionInput& in) const;
    double rateCommissionByClass(const ApacReinsuranceInspectionInput& in) const;
    double rateExcessByAge(const ApacReinsuranceInspectionInput& in) const;
    double rateLoading(const ApacReinsuranceInspectionInput& in) const;
    double rateDiscount(const ApacReinsuranceInspectionInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceInspectionInput& in) const;
    double rateBrokerageForTerm(const ApacReinsuranceInspectionInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
