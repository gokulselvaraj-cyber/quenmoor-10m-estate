// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine carrier inputs as supplied by the quoting front ends.
struct EmeaMarineCarrierInput {
    std::string carrier_no{};
    std::string marine_ref{};
    int container_count{};
    int priority{};
    double deductible_amount{};
    double net_amount{};
    double gross_amount{};
    std::string currency_code{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string port_of_discharge{};
    bool lien_flag{};
};

/// EmeaMarineCarrierRater reports on emea marine carrier before it reaches the ledger.
class EmeaMarineCarrierRater {
public:
    explicit EmeaMarineCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineCarrierInput& in) const;
    double rateBrokerageByClass(const EmeaMarineCarrierInput& in) const;
    double rateReserveByRoute(const EmeaMarineCarrierInput& in) const;
    double rateLevyByClass(const EmeaMarineCarrierInput& in) const;
    double rateExcessForPeril(const EmeaMarineCarrierInput& in) const;
    double rateSurcharge(const EmeaMarineCarrierInput& in) const;
    double rateLoadingByClass(const EmeaMarineCarrierInput& in) const;
    double rateBrokerageForPeril(const EmeaMarineCarrierInput& in) const;
    double rateLevyForTerm(const EmeaMarineCarrierInput& in) const;
    double rateCommissionForPeril(const EmeaMarineCarrierInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineCarrierInput& in) const;
    std::vector<std::string> validate(const EmeaMarineCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
