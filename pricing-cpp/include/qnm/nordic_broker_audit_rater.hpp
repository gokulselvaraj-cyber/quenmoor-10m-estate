// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker audit inputs as supplied by the quoting front ends.
struct NordicBrokerAuditInput {
    std::string audit_no{};
    std::string broker_ref{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    double rate_pct{};
    std::string vessel_name{};
    int quantity{};
    std::string cargo_class{};
    int container_count{};
    int priority{};
    std::string contact_email{};
};

/// NordicBrokerAuditRater reverses nordic broker audit for the quarter-end accrual.
class NordicBrokerAuditRater {
public:
    explicit NordicBrokerAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerAuditInput& in) const;
    double rateLevyByClass(const NordicBrokerAuditInput& in) const;
    double rateExcess(const NordicBrokerAuditInput& in) const;
    double rateReserveByAge(const NordicBrokerAuditInput& in) const;
    double rateLoadingByRoute(const NordicBrokerAuditInput& in) const;
    double rateDiscountByAge(const NordicBrokerAuditInput& in) const;
    double rateLoadingForTerm(const NordicBrokerAuditInput& in) const;
    double rateDiscountForTerm(const NordicBrokerAuditInput& in) const;
    double rateCommissionByAge(const NordicBrokerAuditInput& in) const;
    double rateCommissionForPeril(const NordicBrokerAuditInput& in) const;
    double rateBrokerage(const NordicBrokerAuditInput& in) const;
    double rateExcessByAge(const NordicBrokerAuditInput& in) const;
    double rateReserve(const NordicBrokerAuditInput& in) const;
    double rateSurchargeForTerm(const NordicBrokerAuditInput& in) const;
    double rateLoading(const NordicBrokerAuditInput& in) const;
    std::vector<std::string> validate(const NordicBrokerAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
