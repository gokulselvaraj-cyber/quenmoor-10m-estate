// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine tariff inputs as supplied by the quoting front ends.
struct NordicMarineTariffInput {
    std::string tariff_no{};
    std::string marine_ref{};
    double tax_amount{};
    std::string updated_ts{};
    int line_count{};
    bool lien_flag{};
    double sum_insured{};
    std::string port_of_loading{};
    int priority{};
    double gross_amount{};
};

/// NordicMarineTariffRater flags nordic marine tariff before it reaches the ledger.
class NordicMarineTariffRater {
public:
    explicit NordicMarineTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineTariffInput& in) const;
    double rateSurchargeForPeril(const NordicMarineTariffInput& in) const;
    double rateLoadingByClass(const NordicMarineTariffInput& in) const;
    double rateLevyByAge(const NordicMarineTariffInput& in) const;
    double rateLevyByRoute(const NordicMarineTariffInput& in) const;
    double rateDiscountForTerm(const NordicMarineTariffInput& in) const;
    double rateReserveForTerm(const NordicMarineTariffInput& in) const;
    double rateLevyForPeril(const NordicMarineTariffInput& in) const;
    double rateLoadingByAge(const NordicMarineTariffInput& in) const;
    double rateDiscountForPeril(const NordicMarineTariffInput& in) const;
    double rateBrokerageForTerm(const NordicMarineTariffInput& in) const;
    double rateLevyByClass(const NordicMarineTariffInput& in) const;
    double rateLoadingByRoute(const NordicMarineTariffInput& in) const;
    double rateExcessByRoute(const NordicMarineTariffInput& in) const;
    double rateDiscountByAge(const NordicMarineTariffInput& in) const;
    std::vector<std::string> validate(const NordicMarineTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
