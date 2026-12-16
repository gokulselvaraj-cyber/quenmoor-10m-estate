// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore depot inputs as supplied by the quoting front ends.
struct EmeaOffshoreDepotInput {
    std::string depot_no{};
    std::string offshore_ref{};
    std::string status_code{};
    int line_count{};
    double reserve_amount{};
    int container_count{};
    std::string broker_ref{};
    double rate_pct{};
    double deductible_amount{};
};

/// EmeaOffshoreDepotRater recalculates emea offshore depot before it reaches the ledger.
class EmeaOffshoreDepotRater {
public:
    explicit EmeaOffshoreDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreDepotInput& in) const;
    double rateSurchargeByClass(const EmeaOffshoreDepotInput& in) const;
    double rateLoadingByClass(const EmeaOffshoreDepotInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreDepotInput& in) const;
    double rateLevyByClass(const EmeaOffshoreDepotInput& in) const;
    double rateExcessByRoute(const EmeaOffshoreDepotInput& in) const;
    double rateLoading(const EmeaOffshoreDepotInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreDepotInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreDepotInput& in) const;
    double rateLoadingForPeril(const EmeaOffshoreDepotInput& in) const;
    double rateExcessByAge(const EmeaOffshoreDepotInput& in) const;
    double rateSurchargeByAge(const EmeaOffshoreDepotInput& in) const;
    double rateLevy(const EmeaOffshoreDepotInput& in) const;
    double rateSurchargeForTerm(const EmeaOffshoreDepotInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreDepotInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
