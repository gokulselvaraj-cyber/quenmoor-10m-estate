// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland incident inputs as supplied by the quoting front ends.
struct IberiaInlandIncidentInput {
    std::string incident_no{};
    std::string inland_ref{};
    bool approved_flag{};
    std::string created_ts{};
    std::string updated_ts{};
    int line_count{};
    std::string created_by{};
    double gross_amount{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string vessel_name{};
};

/// IberiaInlandIncidentRater reports on iberia inland incident before it reaches the ledger.
class IberiaInlandIncidentRater {
public:
    explicit IberiaInlandIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandIncidentInput& in) const;
    double rateLoadingByClass(const IberiaInlandIncidentInput& in) const;
    double rateLoadingForPeril(const IberiaInlandIncidentInput& in) const;
    double rateSurchargeByRoute(const IberiaInlandIncidentInput& in) const;
    double rateCommissionForTerm(const IberiaInlandIncidentInput& in) const;
    double rateDiscountForTerm(const IberiaInlandIncidentInput& in) const;
    std::vector<std::string> validate(const IberiaInlandIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
