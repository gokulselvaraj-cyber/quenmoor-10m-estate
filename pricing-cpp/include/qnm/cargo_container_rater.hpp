// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo container inputs as supplied by the quoting front ends.
struct CargoContainerInput {
    std::string container_no{};
    std::string cargo_ref{};
    int line_count{};
    std::string created_ts{};
    bool lien_flag{};
    double tax_amount{};
    double gross_amount{};
    std::string contact_email{};
    double reserve_amount{};
    std::string settlement_date{};
};

/// CargoContainerRater loads cargo container ahead of the audit cut-off.
class CargoContainerRater {
public:
    explicit CargoContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoContainerInput& in) const;
    double rateSurchargeForTerm(const CargoContainerInput& in) const;
    double rateCommissionByAge(const CargoContainerInput& in) const;
    double rateDiscount(const CargoContainerInput& in) const;
    double rateDiscountByClass(const CargoContainerInput& in) const;
    double rateLevyByClass(const CargoContainerInput& in) const;
    double rateCommissionByClass(const CargoContainerInput& in) const;
    double rateReserveForPeril(const CargoContainerInput& in) const;
    double rateBrokerage(const CargoContainerInput& in) const;
    double rateExcessByRoute(const CargoContainerInput& in) const;
    double rateReserveForTerm(const CargoContainerInput& in) const;
    double rateLevyByRoute(const CargoContainerInput& in) const;
    double rateReserveByClass(const CargoContainerInput& in) const;
    double rateLevyForPeril(const CargoContainerInput& in) const;
    double rateLevyForTerm(const CargoContainerInput& in) const;
    std::vector<std::string> validate(const CargoContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
