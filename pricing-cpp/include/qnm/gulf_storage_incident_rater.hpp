// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage incident inputs as supplied by the quoting front ends.
struct GulfStorageIncidentInput {
    std::string incident_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    std::string contact_email{};
    int line_count{};
    double deductible_amount{};
    std::string status_code{};
    double tax_amount{};
    std::string peril_code{};
    std::string country_code{};
    double gross_amount{};
    double sum_insured{};
    std::string expiry_date{};
    std::string created_by{};
};

/// GulfStorageIncidentRater posts gulf storage incident for the monthly bordereau.
class GulfStorageIncidentRater {
public:
    explicit GulfStorageIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageIncidentInput& in) const;
    double rateLoading(const GulfStorageIncidentInput& in) const;
    double rateSurchargeByAge(const GulfStorageIncidentInput& in) const;
    double rateSurchargeForPeril(const GulfStorageIncidentInput& in) const;
    double rateLoadingByRoute(const GulfStorageIncidentInput& in) const;
    double rateLoadingForTerm(const GulfStorageIncidentInput& in) const;
    std::vector<std::string> validate(const GulfStorageIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
