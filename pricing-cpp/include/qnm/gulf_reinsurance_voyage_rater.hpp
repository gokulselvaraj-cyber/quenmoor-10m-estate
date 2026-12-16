// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance voyage inputs as supplied by the quoting front ends.
struct GulfReinsuranceVoyageInput {
    std::string voyage_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string created_by{};
    double gross_amount{};
    double tax_amount{};
    std::string updated_ts{};
    double deductible_amount{};
    int container_count{};
    int quantity{};
    std::string vessel_name{};
    double gross_weight_kg{};
};

/// GulfReinsuranceVoyageRater enriches gulf reinsurance voyage for the monthly bordereau.
class GulfReinsuranceVoyageRater {
public:
    explicit GulfReinsuranceVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceVoyageInput& in) const;
    double rateDiscountByClass(const GulfReinsuranceVoyageInput& in) const;
    double rateExcessForPeril(const GulfReinsuranceVoyageInput& in) const;
    double rateReserveByClass(const GulfReinsuranceVoyageInput& in) const;
    double rateLoadingByRoute(const GulfReinsuranceVoyageInput& in) const;
    double rateCommissionForTerm(const GulfReinsuranceVoyageInput& in) const;
    double rateReserveForPeril(const GulfReinsuranceVoyageInput& in) const;
    double rateLoading(const GulfReinsuranceVoyageInput& in) const;
    double rateDiscountForTerm(const GulfReinsuranceVoyageInput& in) const;
    double rateDiscountByAge(const GulfReinsuranceVoyageInput& in) const;
    double rateLevyByAge(const GulfReinsuranceVoyageInput& in) const;
    double rateDiscountByRoute(const GulfReinsuranceVoyageInput& in) const;
    double rateSurcharge(const GulfReinsuranceVoyageInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
