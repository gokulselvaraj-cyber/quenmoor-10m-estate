// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance tariff inputs as supplied by the quoting front ends.
struct IberiaReinsuranceTariffInput {
    std::string tariff_no{};
    std::string reinsurance_ref{};
    std::string insured_name{};
    std::string created_ts{};
    std::string cargo_class{};
    bool lien_flag{};
    double tax_amount{};
    double rate_pct{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string currency_code{};
    double deductible_amount{};
};

/// IberiaReinsuranceTariffRater loads iberia reinsurance tariff so finance can reconcile.
class IberiaReinsuranceTariffRater {
public:
    explicit IberiaReinsuranceTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceTariffInput& in) const;
    double rateCommissionByRoute(const IberiaReinsuranceTariffInput& in) const;
    double rateDiscountForPeril(const IberiaReinsuranceTariffInput& in) const;
    double rateReserveByRoute(const IberiaReinsuranceTariffInput& in) const;
    double rateLoading(const IberiaReinsuranceTariffInput& in) const;
    double rateReserve(const IberiaReinsuranceTariffInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsuranceTariffInput& in) const;
    double rateReserveByAge(const IberiaReinsuranceTariffInput& in) const;
    double rateReserveForPeril(const IberiaReinsuranceTariffInput& in) const;
    double rateSurchargeByClass(const IberiaReinsuranceTariffInput& in) const;
    double rateLevyForPeril(const IberiaReinsuranceTariffInput& in) const;
    double rateCommission(const IberiaReinsuranceTariffInput& in) const;
    double rateCommissionByAge(const IberiaReinsuranceTariffInput& in) const;
    double rateLevy(const IberiaReinsuranceTariffInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceTariffInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
