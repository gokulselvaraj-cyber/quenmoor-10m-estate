// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage inspection inputs as supplied by the quoting front ends.
struct EmeaStorageInspectionInput {
    std::string inspection_no{};
    std::string storage_ref{};
    double reserve_amount{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string expiry_date{};
    std::string insured_name{};
    bool approved_flag{};
    double gross_weight_kg{};
};

/// EmeaStorageInspectionRater approves emea storage inspection when the surveyor report arrives.
class EmeaStorageInspectionRater {
public:
    explicit EmeaStorageInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageInspectionInput& in) const;
    double rateLevyByClass(const EmeaStorageInspectionInput& in) const;
    double rateSurcharge(const EmeaStorageInspectionInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageInspectionInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageInspectionInput& in) const;
    double rateLevy(const EmeaStorageInspectionInput& in) const;
    double rateLoadingByAge(const EmeaStorageInspectionInput& in) const;
    std::vector<std::string> validate(const EmeaStorageInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
