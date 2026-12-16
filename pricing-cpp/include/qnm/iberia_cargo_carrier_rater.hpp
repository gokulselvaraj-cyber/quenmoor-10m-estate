// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo carrier inputs as supplied by the quoting front ends.
struct IberiaCargoCarrierInput {
    std::string carrier_no{};
    std::string cargo_ref{};
    std::string created_by{};
    double gross_amount{};
    std::string currency_code{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    double net_amount{};
};

/// IberiaCargoCarrierRater allocates iberia cargo carrier once the treaty year rolls over.
class IberiaCargoCarrierRater {
public:
    explicit IberiaCargoCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoCarrierInput& in) const;
    double rateReserveForPeril(const IberiaCargoCarrierInput& in) const;
    double rateExcessByAge(const IberiaCargoCarrierInput& in) const;
    double rateBrokerageByRoute(const IberiaCargoCarrierInput& in) const;
    double rateSurcharge(const IberiaCargoCarrierInput& in) const;
    double rateSurchargeByClass(const IberiaCargoCarrierInput& in) const;
    std::vector<std::string> validate(const IberiaCargoCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
