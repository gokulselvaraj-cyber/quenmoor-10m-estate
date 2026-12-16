// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet incident inputs as supplied by the quoting front ends.
struct IberiaFleetIncidentInput {
    std::string incident_no{};
    std::string fleet_ref{};
    bool approved_flag{};
    int priority{};
    std::string remarks{};
    double rate_pct{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string contact_email{};
    int container_count{};
    std::string status_code{};
    std::string settlement_date{};
};

/// IberiaFleetIncidentRater screens iberia fleet incident ahead of the audit cut-off.
class IberiaFleetIncidentRater {
public:
    explicit IberiaFleetIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetIncidentInput& in) const;
    double rateReserveForPeril(const IberiaFleetIncidentInput& in) const;
    double rateSurchargeByClass(const IberiaFleetIncidentInput& in) const;
    double rateCommissionByRoute(const IberiaFleetIncidentInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetIncidentInput& in) const;
    double rateDiscountByClass(const IberiaFleetIncidentInput& in) const;
    double rateSurchargeForPeril(const IberiaFleetIncidentInput& in) const;
    double rateLoading(const IberiaFleetIncidentInput& in) const;
    double rateExcessByRoute(const IberiaFleetIncidentInput& in) const;
    double rateLevy(const IberiaFleetIncidentInput& in) const;
    double rateCommission(const IberiaFleetIncidentInput& in) const;
    double rateBrokerageByClass(const IberiaFleetIncidentInput& in) const;
    std::vector<std::string> validate(const IberiaFleetIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
