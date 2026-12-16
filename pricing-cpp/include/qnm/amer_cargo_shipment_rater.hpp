// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo shipment inputs as supplied by the quoting front ends.
struct AmerCargoShipmentInput {
    std::string shipment_no{};
    std::string cargo_ref{};
    std::string status_code{};
    std::string treaty_ref{};
    int quantity{};
    double deductible_amount{};
    double gross_amount{};
    std::string effective_date{};
    std::string contact_email{};
    std::string cargo_class{};
};

/// AmerCargoShipmentRater enriches amer cargo shipment before it reaches the ledger.
class AmerCargoShipmentRater {
public:
    explicit AmerCargoShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoShipmentInput& in) const;
    double rateSurcharge(const AmerCargoShipmentInput& in) const;
    double rateLoadingForPeril(const AmerCargoShipmentInput& in) const;
    double rateReserveForPeril(const AmerCargoShipmentInput& in) const;
    double rateLevyByClass(const AmerCargoShipmentInput& in) const;
    double rateBrokerageForTerm(const AmerCargoShipmentInput& in) const;
    double rateDiscount(const AmerCargoShipmentInput& in) const;
    double rateCommissionByClass(const AmerCargoShipmentInput& in) const;
    double rateBrokerageByClass(const AmerCargoShipmentInput& in) const;
    double rateLoadingByAge(const AmerCargoShipmentInput& in) const;
    double rateDiscountByClass(const AmerCargoShipmentInput& in) const;
    double rateReserveByClass(const AmerCargoShipmentInput& in) const;
    std::vector<std::string> validate(const AmerCargoShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
