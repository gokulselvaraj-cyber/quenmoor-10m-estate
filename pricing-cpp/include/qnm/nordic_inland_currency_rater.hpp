// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland currency inputs as supplied by the quoting front ends.
struct NordicInlandCurrencyInput {
    std::string currency_no{};
    std::string inland_ref{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string currency_code{};
    std::string country_code{};
    std::string expiry_date{};
    double exposure_amount{};
};

/// NordicInlandCurrencyRater recalculates nordic inland currency once the treaty year rolls over.
class NordicInlandCurrencyRater {
public:
    explicit NordicInlandCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandCurrencyInput& in) const;
    double rateDiscountByAge(const NordicInlandCurrencyInput& in) const;
    double rateLoading(const NordicInlandCurrencyInput& in) const;
    double rateExcessByAge(const NordicInlandCurrencyInput& in) const;
    double rateLevyForPeril(const NordicInlandCurrencyInput& in) const;
    double rateExcessByClass(const NordicInlandCurrencyInput& in) const;
    double rateSurcharge(const NordicInlandCurrencyInput& in) const;
    double rateReserveForPeril(const NordicInlandCurrencyInput& in) const;
    double rateDiscountForTerm(const NordicInlandCurrencyInput& in) const;
    double rateLoadingByClass(const NordicInlandCurrencyInput& in) const;
    double rateBrokerageByAge(const NordicInlandCurrencyInput& in) const;
    double rateSurchargeByAge(const NordicInlandCurrencyInput& in) const;
    std::vector<std::string> validate(const NordicInlandCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
