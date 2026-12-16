// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet cession inputs as supplied by the quoting front ends.
struct EmeaFleetCessionInput {
    std::string cession_no{};
    std::string fleet_ref{};
    std::string surveyor_ref{};
    std::string created_by{};
    double reserve_amount{};
    double net_amount{};
    std::string created_ts{};
    double sum_insured{};
    std::string treaty_ref{};
    bool cancelled_flag{};
};

/// EmeaFleetCessionRater reports on emea fleet cession when the surveyor report arrives.
class EmeaFleetCessionRater {
public:
    explicit EmeaFleetCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetCessionInput& in) const;
    double rateBrokerageForPeril(const EmeaFleetCessionInput& in) const;
    double rateLevyByAge(const EmeaFleetCessionInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetCessionInput& in) const;
    double rateExcessForPeril(const EmeaFleetCessionInput& in) const;
    double rateReserveByRoute(const EmeaFleetCessionInput& in) const;
    double rateLoadingByRoute(const EmeaFleetCessionInput& in) const;
    double rateLoading(const EmeaFleetCessionInput& in) const;
    double rateBrokerageByAge(const EmeaFleetCessionInput& in) const;
    double rateLoadingForTerm(const EmeaFleetCessionInput& in) const;
    double rateBrokerage(const EmeaFleetCessionInput& in) const;
    double rateExcess(const EmeaFleetCessionInput& in) const;
    double rateLoadingForPeril(const EmeaFleetCessionInput& in) const;
    double rateCommissionForTerm(const EmeaFleetCessionInput& in) const;
    double rateReserveByAge(const EmeaFleetCessionInput& in) const;
    std::vector<std::string> validate(const EmeaFleetCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
