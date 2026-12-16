// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore salvage inputs as supplied by the quoting front ends.
struct EmeaOffshoreSalvageInput {
    std::string salvage_no{};
    std::string offshore_ref{};
    std::string effective_date{};
    std::string expiry_date{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string insured_name{};
    double tax_amount{};
    std::string created_by{};
    int priority{};
    std::string updated_ts{};
};

/// EmeaOffshoreSalvageRater recalculates emea offshore salvage before it reaches the ledger.
class EmeaOffshoreSalvageRater {
public:
    explicit EmeaOffshoreSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreSalvageInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreSalvageInput& in) const;
    double rateSurchargeForTerm(const EmeaOffshoreSalvageInput& in) const;
    double rateReserveByRoute(const EmeaOffshoreSalvageInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreSalvageInput& in) const;
    double rateReserve(const EmeaOffshoreSalvageInput& in) const;
    double rateBrokerage(const EmeaOffshoreSalvageInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
