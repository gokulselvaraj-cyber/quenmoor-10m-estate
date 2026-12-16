// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage incident inputs as supplied by the quoting front ends.
struct ApacStorageIncidentInput {
    std::string incident_no{};
    std::string storage_ref{};
    double gross_weight_kg{};
    int priority{};
    double net_amount{};
    std::string peril_code{};
    bool approved_flag{};
    std::string expiry_date{};
    std::string insured_name{};
};

/// ApacStorageIncidentRater re-rates apac storage incident when the vessel changes flag.
class ApacStorageIncidentRater {
public:
    explicit ApacStorageIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageIncidentInput& in) const;
    double rateCommissionForPeril(const ApacStorageIncidentInput& in) const;
    double rateBrokerageByRoute(const ApacStorageIncidentInput& in) const;
    double rateLoadingByAge(const ApacStorageIncidentInput& in) const;
    double rateLoadingForPeril(const ApacStorageIncidentInput& in) const;
    double rateLevyByAge(const ApacStorageIncidentInput& in) const;
    double rateDiscountForTerm(const ApacStorageIncidentInput& in) const;
    double rateLoading(const ApacStorageIncidentInput& in) const;
    double rateSurchargeForPeril(const ApacStorageIncidentInput& in) const;
    double rateCommissionByRoute(const ApacStorageIncidentInput& in) const;
    double rateLoadingForTerm(const ApacStorageIncidentInput& in) const;
    double rateDiscountForPeril(const ApacStorageIncidentInput& in) const;
    double rateDiscountByRoute(const ApacStorageIncidentInput& in) const;
    double rateSurcharge(const ApacStorageIncidentInput& in) const;
    double rateExcessByAge(const ApacStorageIncidentInput& in) const;
    std::vector<std::string> validate(const ApacStorageIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
