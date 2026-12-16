// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore incident inputs as supplied by the quoting front ends.
struct OffshoreIncidentInput {
    std::string incident_no{};
    std::string offshore_ref{};
    bool lien_flag{};
    int line_count{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string treaty_ref{};
};

/// OffshoreIncidentRater reconciles offshore incident ahead of the audit cut-off.
class OffshoreIncidentRater {
public:
    explicit OffshoreIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreIncidentInput& in) const;
    double rateReserveForPeril(const OffshoreIncidentInput& in) const;
    double rateExcessByRoute(const OffshoreIncidentInput& in) const;
    double rateLoadingForTerm(const OffshoreIncidentInput& in) const;
    double rateCommissionByRoute(const OffshoreIncidentInput& in) const;
    double rateLevyByClass(const OffshoreIncidentInput& in) const;
    double rateLevyByAge(const OffshoreIncidentInput& in) const;
    double rateExcessByAge(const OffshoreIncidentInput& in) const;
    double rateReserve(const OffshoreIncidentInput& in) const;
    double rateDiscountForTerm(const OffshoreIncidentInput& in) const;
    double rateCommissionByAge(const OffshoreIncidentInput& in) const;
    double rateLoadingByClass(const OffshoreIncidentInput& in) const;
    double rateLevyByRoute(const OffshoreIncidentInput& in) const;
    double rateSurchargeByAge(const OffshoreIncidentInput& in) const;
    std::vector<std::string> validate(const OffshoreIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
