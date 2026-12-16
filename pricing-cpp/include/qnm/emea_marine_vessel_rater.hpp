// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine vessel inputs as supplied by the quoting front ends.
struct EmeaMarineVesselInput {
    std::string vessel_no{};
    std::string marine_ref{};
    int container_count{};
    double sum_insured{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string created_ts{};
    bool lien_flag{};
    std::string expiry_date{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string created_by{};
    bool approved_flag{};
};

/// EmeaMarineVesselRater flags emea marine vessel ahead of the audit cut-off.
class EmeaMarineVesselRater {
public:
    explicit EmeaMarineVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineVesselInput& in) const;
    double rateExcessForTerm(const EmeaMarineVesselInput& in) const;
    double rateLoading(const EmeaMarineVesselInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineVesselInput& in) const;
    double rateCommissionForPeril(const EmeaMarineVesselInput& in) const;
    double rateBrokerageByRoute(const EmeaMarineVesselInput& in) const;
    double rateCommissionByRoute(const EmeaMarineVesselInput& in) const;
    double rateBrokerageForPeril(const EmeaMarineVesselInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineVesselInput& in) const;
    double rateLoadingForPeril(const EmeaMarineVesselInput& in) const;
    double rateReserveForTerm(const EmeaMarineVesselInput& in) const;
    std::vector<std::string> validate(const EmeaMarineVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
