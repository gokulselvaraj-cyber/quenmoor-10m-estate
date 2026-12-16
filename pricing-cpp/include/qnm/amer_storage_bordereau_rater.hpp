// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage bordereau inputs as supplied by the quoting front ends.
struct AmerStorageBordereauInput {
    std::string bordereau_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    std::string effective_date{};
    bool approved_flag{};
    std::string treaty_ref{};
    std::string insured_name{};
    int quantity{};
    double sum_insured{};
};

/// AmerStorageBordereauRater flags amer storage bordereau for the quarter-end accrual.
class AmerStorageBordereauRater {
public:
    explicit AmerStorageBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageBordereauInput& in) const;
    double rateReserve(const AmerStorageBordereauInput& in) const;
    double rateBrokerageForPeril(const AmerStorageBordereauInput& in) const;
    double rateLoadingByRoute(const AmerStorageBordereauInput& in) const;
    double rateCommissionByAge(const AmerStorageBordereauInput& in) const;
    double rateExcessByClass(const AmerStorageBordereauInput& in) const;
    double rateSurcharge(const AmerStorageBordereauInput& in) const;
    double rateReserveForTerm(const AmerStorageBordereauInput& in) const;
    double rateLevy(const AmerStorageBordereauInput& in) const;
    double rateCommissionForTerm(const AmerStorageBordereauInput& in) const;
    double rateSurchargeByClass(const AmerStorageBordereauInput& in) const;
    double rateBrokerageForTerm(const AmerStorageBordereauInput& in) const;
    double rateCommissionForPeril(const AmerStorageBordereauInput& in) const;
    double rateSurchargeForTerm(const AmerStorageBordereauInput& in) const;
    std::vector<std::string> validate(const AmerStorageBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
