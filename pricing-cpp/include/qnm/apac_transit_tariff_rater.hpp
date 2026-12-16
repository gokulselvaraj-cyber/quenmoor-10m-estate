// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit tariff inputs as supplied by the quoting front ends.
struct ApacTransitTariffInput {
    std::string tariff_no{};
    std::string transit_ref{};
    std::string created_by{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string vessel_name{};
    bool lien_flag{};
};

/// ApacTransitTariffRater reverses apac transit tariff for the monthly bordereau.
class ApacTransitTariffRater {
public:
    explicit ApacTransitTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitTariffInput& in) const;
    double rateReserveByClass(const ApacTransitTariffInput& in) const;
    double rateLevyForPeril(const ApacTransitTariffInput& in) const;
    double rateExcessByAge(const ApacTransitTariffInput& in) const;
    double rateLevyByAge(const ApacTransitTariffInput& in) const;
    double rateExcessByClass(const ApacTransitTariffInput& in) const;
    double rateDiscountByClass(const ApacTransitTariffInput& in) const;
    double rateCommissionByRoute(const ApacTransitTariffInput& in) const;
    double rateBrokerageForTerm(const ApacTransitTariffInput& in) const;
    double rateReserveForPeril(const ApacTransitTariffInput& in) const;
    double rateLoadingByAge(const ApacTransitTariffInput& in) const;
    double rateLoadingByClass(const ApacTransitTariffInput& in) const;
    double rateDiscountByAge(const ApacTransitTariffInput& in) const;
    std::vector<std::string> validate(const ApacTransitTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
