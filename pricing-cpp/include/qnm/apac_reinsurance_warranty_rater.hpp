// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance warranty inputs as supplied by the quoting front ends.
struct ApacReinsuranceWarrantyInput {
    std::string warranty_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string effective_date{};
    int quantity{};
    double net_amount{};
    std::string treaty_ref{};
};

/// ApacReinsuranceWarrantyRater validates apac reinsurance warranty for the quarter-end accrual.
class ApacReinsuranceWarrantyRater {
public:
    explicit ApacReinsuranceWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceWarrantyInput& in) const;
    double rateBrokerageByAge(const ApacReinsuranceWarrantyInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceWarrantyInput& in) const;
    double rateSurcharge(const ApacReinsuranceWarrantyInput& in) const;
    double rateExcessByRoute(const ApacReinsuranceWarrantyInput& in) const;
    double rateDiscountForTerm(const ApacReinsuranceWarrantyInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
