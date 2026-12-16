// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project warranty inputs as supplied by the quoting front ends.
struct ApacProjectWarrantyInput {
    std::string warranty_no{};
    std::string project_ref{};
    std::string created_ts{};
    int line_count{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string contact_email{};
    double rate_pct{};
    double gross_amount{};
    std::string currency_code{};
};

/// ApacProjectWarrantyRater approves apac project warranty when the surveyor report arrives.
class ApacProjectWarrantyRater {
public:
    explicit ApacProjectWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectWarrantyInput& in) const;
    double rateReserveForPeril(const ApacProjectWarrantyInput& in) const;
    double rateSurchargeForPeril(const ApacProjectWarrantyInput& in) const;
    double rateCommission(const ApacProjectWarrantyInput& in) const;
    double rateBrokerageForTerm(const ApacProjectWarrantyInput& in) const;
    double rateLoading(const ApacProjectWarrantyInput& in) const;
    double rateBrokerageForPeril(const ApacProjectWarrantyInput& in) const;
    double rateDiscount(const ApacProjectWarrantyInput& in) const;
    double rateLevy(const ApacProjectWarrantyInput& in) const;
    double rateDiscountByAge(const ApacProjectWarrantyInput& in) const;
    double rateCommissionForTerm(const ApacProjectWarrantyInput& in) const;
    double rateLoadingForPeril(const ApacProjectWarrantyInput& in) const;
    std::vector<std::string> validate(const ApacProjectWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
