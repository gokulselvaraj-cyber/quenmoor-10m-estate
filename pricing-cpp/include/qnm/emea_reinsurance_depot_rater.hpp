// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance depot inputs as supplied by the quoting front ends.
struct EmeaReinsuranceDepotInput {
    std::string depot_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    double tax_amount{};
    double deductible_amount{};
    int quantity{};
    std::string status_code{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string created_by{};
    std::string insured_name{};
    std::string vessel_name{};
};

/// EmeaReinsuranceDepotRater extracts emea reinsurance depot once the treaty year rolls over.
class EmeaReinsuranceDepotRater {
public:
    explicit EmeaReinsuranceDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceDepotInput& in) const;
    double rateCommissionForPeril(const EmeaReinsuranceDepotInput& in) const;
    double rateLevy(const EmeaReinsuranceDepotInput& in) const;
    double rateExcessForPeril(const EmeaReinsuranceDepotInput& in) const;
    double rateDiscountForPeril(const EmeaReinsuranceDepotInput& in) const;
    double rateSurchargeForPeril(const EmeaReinsuranceDepotInput& in) const;
    double rateReserveByRoute(const EmeaReinsuranceDepotInput& in) const;
    double rateSurchargeByClass(const EmeaReinsuranceDepotInput& in) const;
    double rateSurcharge(const EmeaReinsuranceDepotInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceDepotInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
