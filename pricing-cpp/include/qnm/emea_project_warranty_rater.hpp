// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project warranty inputs as supplied by the quoting front ends.
struct EmeaProjectWarrantyInput {
    std::string warranty_no{};
    std::string project_ref{};
    std::string peril_code{};
    std::string effective_date{};
    bool approved_flag{};
    std::string settlement_date{};
    bool cancelled_flag{};
    double rate_pct{};
    double sum_insured{};
    std::string updated_ts{};
};

/// EmeaProjectWarrantyRater loads emea project warranty after the broker amends the slip.
class EmeaProjectWarrantyRater {
public:
    explicit EmeaProjectWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectWarrantyInput& in) const;
    double rateSurchargeByAge(const EmeaProjectWarrantyInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectWarrantyInput& in) const;
    double rateBrokerageByRoute(const EmeaProjectWarrantyInput& in) const;
    double rateDiscountByClass(const EmeaProjectWarrantyInput& in) const;
    double rateCommissionByRoute(const EmeaProjectWarrantyInput& in) const;
    double rateBrokerageByAge(const EmeaProjectWarrantyInput& in) const;
    double rateLevyForTerm(const EmeaProjectWarrantyInput& in) const;
    std::vector<std::string> validate(const EmeaProjectWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
