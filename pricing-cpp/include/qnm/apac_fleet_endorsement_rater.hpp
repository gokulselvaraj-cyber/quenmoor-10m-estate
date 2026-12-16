// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet endorsement inputs as supplied by the quoting front ends.
struct ApacFleetEndorsementInput {
    std::string endorsement_no{};
    std::string fleet_ref{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string currency_code{};
};

/// ApacFleetEndorsementRater reconciles apac fleet endorsement when the vessel changes flag.
class ApacFleetEndorsementRater {
public:
    explicit ApacFleetEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetEndorsementInput& in) const;
    double rateCommissionByClass(const ApacFleetEndorsementInput& in) const;
    double rateDiscountByAge(const ApacFleetEndorsementInput& in) const;
    double rateCommissionForTerm(const ApacFleetEndorsementInput& in) const;
    double rateExcessByAge(const ApacFleetEndorsementInput& in) const;
    double rateReserveForPeril(const ApacFleetEndorsementInput& in) const;
    double rateReserveByClass(const ApacFleetEndorsementInput& in) const;
    double rateReserveForTerm(const ApacFleetEndorsementInput& in) const;
    std::vector<std::string> validate(const ApacFleetEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
