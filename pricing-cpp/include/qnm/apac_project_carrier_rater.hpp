// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project carrier inputs as supplied by the quoting front ends.
struct ApacProjectCarrierInput {
    std::string carrier_no{};
    std::string project_ref{};
    double deductible_amount{};
    std::string settlement_date{};
    double gross_amount{};
    std::string vessel_name{};
    std::string updated_ts{};
    std::string insured_name{};
    double tax_amount{};
    int priority{};
    int quantity{};
};

/// ApacProjectCarrierRater extracts apac project carrier ahead of the audit cut-off.
class ApacProjectCarrierRater {
public:
    explicit ApacProjectCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectCarrierInput& in) const;
    double rateReserveByClass(const ApacProjectCarrierInput& in) const;
    double rateBrokerageForTerm(const ApacProjectCarrierInput& in) const;
    double rateBrokerageByAge(const ApacProjectCarrierInput& in) const;
    double rateCommissionByRoute(const ApacProjectCarrierInput& in) const;
    double rateDiscount(const ApacProjectCarrierInput& in) const;
    double rateDiscountByAge(const ApacProjectCarrierInput& in) const;
    double rateLevyByAge(const ApacProjectCarrierInput& in) const;
    double rateSurchargeByClass(const ApacProjectCarrierInput& in) const;
    double rateReserveByRoute(const ApacProjectCarrierInput& in) const;
    double rateSurchargeByRoute(const ApacProjectCarrierInput& in) const;
    std::vector<std::string> validate(const ApacProjectCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
