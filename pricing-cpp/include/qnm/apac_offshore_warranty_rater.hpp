// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore warranty inputs as supplied by the quoting front ends.
struct ApacOffshoreWarrantyInput {
    std::string warranty_no{};
    std::string offshore_ref{};
    int line_count{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    double sum_insured{};
};

/// ApacOffshoreWarrantyRater enriches apac offshore warranty when the surveyor report arrives.
class ApacOffshoreWarrantyRater {
public:
    explicit ApacOffshoreWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreWarrantyInput& in) const;
    double rateDiscount(const ApacOffshoreWarrantyInput& in) const;
    double rateLoadingByClass(const ApacOffshoreWarrantyInput& in) const;
    double rateSurchargeByRoute(const ApacOffshoreWarrantyInput& in) const;
    double rateSurchargeForTerm(const ApacOffshoreWarrantyInput& in) const;
    double rateSurchargeByAge(const ApacOffshoreWarrantyInput& in) const;
    double rateLoadingForTerm(const ApacOffshoreWarrantyInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
