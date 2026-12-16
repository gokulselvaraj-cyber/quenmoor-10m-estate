// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo tariff inputs as supplied by the quoting front ends.
struct IberiaCargoTariffInput {
    std::string tariff_no{};
    std::string cargo_ref{};
    double gross_amount{};
    std::string broker_ref{};
    int priority{};
    std::string status_code{};
    std::string vessel_name{};
    std::string expiry_date{};
    std::string insured_name{};
    int quantity{};
    std::string country_code{};
    std::string created_by{};
    double tax_amount{};
};

/// IberiaCargoTariffRater allocates iberia cargo tariff when the surveyor report arrives.
class IberiaCargoTariffRater {
public:
    explicit IberiaCargoTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoTariffInput& in) const;
    double rateExcessForPeril(const IberiaCargoTariffInput& in) const;
    double rateCommissionForPeril(const IberiaCargoTariffInput& in) const;
    double rateSurchargeByClass(const IberiaCargoTariffInput& in) const;
    double rateDiscountForTerm(const IberiaCargoTariffInput& in) const;
    double rateExcessForTerm(const IberiaCargoTariffInput& in) const;
    double rateBrokerageForTerm(const IberiaCargoTariffInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoTariffInput& in) const;
    double rateBrokerage(const IberiaCargoTariffInput& in) const;
    double rateLevy(const IberiaCargoTariffInput& in) const;
    double rateReserveByRoute(const IberiaCargoTariffInput& in) const;
    std::vector<std::string> validate(const IberiaCargoTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
