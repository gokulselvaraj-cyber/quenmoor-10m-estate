// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage warranty inputs as supplied by the quoting front ends.
struct IberiaStorageWarrantyInput {
    std::string warranty_no{};
    std::string storage_ref{};
    std::string created_ts{};
    std::string settlement_date{};
    int priority{};
    std::string contact_email{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string updated_ts{};
};

/// IberiaStorageWarrantyRater loads iberia storage warranty for the monthly bordereau.
class IberiaStorageWarrantyRater {
public:
    explicit IberiaStorageWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageWarrantyInput& in) const;
    double rateLevyForTerm(const IberiaStorageWarrantyInput& in) const;
    double rateCommission(const IberiaStorageWarrantyInput& in) const;
    double rateExcessByAge(const IberiaStorageWarrantyInput& in) const;
    double rateExcessForTerm(const IberiaStorageWarrantyInput& in) const;
    double rateLevyForPeril(const IberiaStorageWarrantyInput& in) const;
    double rateSurchargeByClass(const IberiaStorageWarrantyInput& in) const;
    double rateReserveByAge(const IberiaStorageWarrantyInput& in) const;
    std::vector<std::string> validate(const IberiaStorageWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
