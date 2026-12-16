// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker tariff inputs as supplied by the quoting front ends.
struct EmeaBrokerTariffInput {
    std::string tariff_no{};
    std::string broker_ref{};
    std::string vessel_name{};
    double gross_amount{};
    double reserve_amount{};
    double gross_weight_kg{};
    int quantity{};
    bool lien_flag{};
    std::string cargo_class{};
};

/// EmeaBrokerTariffRater loads emea broker tariff so finance can reconcile.
class EmeaBrokerTariffRater {
public:
    explicit EmeaBrokerTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerTariffInput& in) const;
    double rateCommission(const EmeaBrokerTariffInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerTariffInput& in) const;
    double rateBrokerageByClass(const EmeaBrokerTariffInput& in) const;
    double rateCommissionForTerm(const EmeaBrokerTariffInput& in) const;
    double rateExcessByRoute(const EmeaBrokerTariffInput& in) const;
    double rateDiscountByAge(const EmeaBrokerTariffInput& in) const;
    double rateLevyForTerm(const EmeaBrokerTariffInput& in) const;
    double rateExcessForTerm(const EmeaBrokerTariffInput& in) const;
    double rateSurchargeByRoute(const EmeaBrokerTariffInput& in) const;
    double rateExcess(const EmeaBrokerTariffInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerTariffInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerTariffInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
