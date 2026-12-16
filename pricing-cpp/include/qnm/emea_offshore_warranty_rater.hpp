// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore warranty inputs as supplied by the quoting front ends.
struct EmeaOffshoreWarrantyInput {
    std::string warranty_no{};
    std::string offshore_ref{};
    std::string expiry_date{};
    std::string insured_name{};
    double tax_amount{};
    std::string created_by{};
    std::string effective_date{};
    bool approved_flag{};
    double reserve_amount{};
    std::string vessel_name{};
};

/// EmeaOffshoreWarrantyRater approves emea offshore warranty ahead of the audit cut-off.
class EmeaOffshoreWarrantyRater {
public:
    explicit EmeaOffshoreWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreWarrantyInput& in) const;
    double rateSurcharge(const EmeaOffshoreWarrantyInput& in) const;
    double rateLevyByRoute(const EmeaOffshoreWarrantyInput& in) const;
    double rateLevy(const EmeaOffshoreWarrantyInput& in) const;
    double rateCommissionForTerm(const EmeaOffshoreWarrantyInput& in) const;
    double rateExcess(const EmeaOffshoreWarrantyInput& in) const;
    double rateReserve(const EmeaOffshoreWarrantyInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
