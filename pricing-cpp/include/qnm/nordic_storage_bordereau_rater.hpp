// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage bordereau inputs as supplied by the quoting front ends.
struct NordicStorageBordereauInput {
    std::string bordereau_no{};
    std::string storage_ref{};
    std::string surveyor_ref{};
    std::string peril_code{};
    double tax_amount{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string broker_ref{};
    double rate_pct{};
    std::string effective_date{};
};

/// NordicStorageBordereauRater posts nordic storage bordereau for sanction screening.
class NordicStorageBordereauRater {
public:
    explicit NordicStorageBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageBordereauInput& in) const;
    double rateReserveForPeril(const NordicStorageBordereauInput& in) const;
    double rateLevy(const NordicStorageBordereauInput& in) const;
    double rateLevyForTerm(const NordicStorageBordereauInput& in) const;
    double rateDiscountForTerm(const NordicStorageBordereauInput& in) const;
    double rateSurchargeForTerm(const NordicStorageBordereauInput& in) const;
    double rateLevyByRoute(const NordicStorageBordereauInput& in) const;
    double rateExcessByClass(const NordicStorageBordereauInput& in) const;
    double rateCommissionByRoute(const NordicStorageBordereauInput& in) const;
    double rateLevyForPeril(const NordicStorageBordereauInput& in) const;
    double rateExcessByRoute(const NordicStorageBordereauInput& in) const;
    double rateSurchargeByRoute(const NordicStorageBordereauInput& in) const;
    double rateBrokerage(const NordicStorageBordereauInput& in) const;
    double rateSurchargeByAge(const NordicStorageBordereauInput& in) const;
    double rateCommissionByAge(const NordicStorageBordereauInput& in) const;
    std::vector<std::string> validate(const NordicStorageBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
