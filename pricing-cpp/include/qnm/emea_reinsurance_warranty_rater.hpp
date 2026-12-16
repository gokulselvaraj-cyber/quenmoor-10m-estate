// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance warranty inputs as supplied by the quoting front ends.
struct EmeaReinsuranceWarrantyInput {
    std::string warranty_no{};
    std::string reinsurance_ref{};
    double net_amount{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string effective_date{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string remarks{};
};

/// EmeaReinsuranceWarrantyRater extracts emea reinsurance warranty ahead of the audit cut-off.
class EmeaReinsuranceWarrantyRater {
public:
    explicit EmeaReinsuranceWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceWarrantyInput& in) const;
    double rateSurcharge(const EmeaReinsuranceWarrantyInput& in) const;
    double rateLevyByClass(const EmeaReinsuranceWarrantyInput& in) const;
    double rateBrokerageForTerm(const EmeaReinsuranceWarrantyInput& in) const;
    double rateReserveByAge(const EmeaReinsuranceWarrantyInput& in) const;
    double rateBrokerageForPeril(const EmeaReinsuranceWarrantyInput& in) const;
    double rateReserveForTerm(const EmeaReinsuranceWarrantyInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceWarrantyInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
