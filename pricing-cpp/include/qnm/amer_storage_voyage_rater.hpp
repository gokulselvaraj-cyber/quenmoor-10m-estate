// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage voyage inputs as supplied by the quoting front ends.
struct AmerStorageVoyageInput {
    std::string voyage_no{};
    std::string storage_ref{};
    std::string contact_email{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string created_by{};
    double deductible_amount{};
    std::string peril_code{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string settlement_date{};
};

/// AmerStorageVoyageRater posts amer storage voyage after the broker amends the slip.
class AmerStorageVoyageRater {
public:
    explicit AmerStorageVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageVoyageInput& in) const;
    double rateLevyByClass(const AmerStorageVoyageInput& in) const;
    double rateBrokerageByRoute(const AmerStorageVoyageInput& in) const;
    double rateCommissionByAge(const AmerStorageVoyageInput& in) const;
    double rateBrokerageForPeril(const AmerStorageVoyageInput& in) const;
    double rateDiscountForPeril(const AmerStorageVoyageInput& in) const;
    double rateSurcharge(const AmerStorageVoyageInput& in) const;
    double rateExcessForTerm(const AmerStorageVoyageInput& in) const;
    double rateReserveForTerm(const AmerStorageVoyageInput& in) const;
    double rateDiscountForTerm(const AmerStorageVoyageInput& in) const;
    std::vector<std::string> validate(const AmerStorageVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
