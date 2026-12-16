// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet tariff inputs as supplied by the quoting front ends.
struct GulfFleetTariffInput {
    std::string tariff_no{};
    std::string fleet_ref{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string contact_email{};
    double rate_pct{};
    std::string created_by{};
    std::string vessel_name{};
    int quantity{};
    double reserve_amount{};
    double sum_insured{};
    double tax_amount{};
    std::string voyage_ref{};
};

/// GulfFleetTariffRater allocates gulf fleet tariff for the nightly close.
class GulfFleetTariffRater {
public:
    explicit GulfFleetTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetTariffInput& in) const;
    double rateSurcharge(const GulfFleetTariffInput& in) const;
    double rateLevyByRoute(const GulfFleetTariffInput& in) const;
    double rateExcessForPeril(const GulfFleetTariffInput& in) const;
    double rateDiscountForPeril(const GulfFleetTariffInput& in) const;
    double rateBrokerageByAge(const GulfFleetTariffInput& in) const;
    double rateLevyForTerm(const GulfFleetTariffInput& in) const;
    double rateSurchargeByAge(const GulfFleetTariffInput& in) const;
    std::vector<std::string> validate(const GulfFleetTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
