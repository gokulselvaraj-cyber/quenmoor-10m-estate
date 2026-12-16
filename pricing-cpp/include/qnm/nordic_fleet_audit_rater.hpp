// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet audit inputs as supplied by the quoting front ends.
struct NordicFleetAuditInput {
    std::string audit_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    std::string surveyor_ref{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string peril_code{};
};

/// NordicFleetAuditRater posts nordic fleet audit for the monthly bordereau.
class NordicFleetAuditRater {
public:
    explicit NordicFleetAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetAuditInput& in) const;
    double rateLevyForPeril(const NordicFleetAuditInput& in) const;
    double rateLoading(const NordicFleetAuditInput& in) const;
    double rateLoadingByClass(const NordicFleetAuditInput& in) const;
    double rateLoadingForPeril(const NordicFleetAuditInput& in) const;
    double rateBrokerageByRoute(const NordicFleetAuditInput& in) const;
    double rateReserveByClass(const NordicFleetAuditInput& in) const;
    double rateCommissionForPeril(const NordicFleetAuditInput& in) const;
    double rateSurchargeByClass(const NordicFleetAuditInput& in) const;
    double rateLoadingByRoute(const NordicFleetAuditInput& in) const;
    std::vector<std::string> validate(const NordicFleetAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
