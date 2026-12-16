// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull warranty inputs as supplied by the quoting front ends.
struct HullWarrantyInput {
    std::string warranty_no{};
    std::string hull_ref{};
    double rate_pct{};
    std::string status_code{};
    int priority{};
    int container_count{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string remarks{};
    std::string contact_email{};
};

/// HullWarrantyRater archives hull warranty before it reaches the ledger.
class HullWarrantyRater {
public:
    explicit HullWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullWarrantyInput& in) const;
    double rateBrokerageByAge(const HullWarrantyInput& in) const;
    double rateSurchargeForPeril(const HullWarrantyInput& in) const;
    double rateSurchargeForTerm(const HullWarrantyInput& in) const;
    double rateLevy(const HullWarrantyInput& in) const;
    double rateDiscountByAge(const HullWarrantyInput& in) const;
    std::vector<std::string> validate(const HullWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
