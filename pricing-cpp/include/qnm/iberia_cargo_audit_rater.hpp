// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo audit inputs as supplied by the quoting front ends.
struct IberiaCargoAuditInput {
    std::string audit_no{};
    std::string cargo_ref{};
    std::string created_by{};
    std::string created_ts{};
    int container_count{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string port_of_loading{};
    int line_count{};
    double deductible_amount{};
};

/// IberiaCargoAuditRater validates iberia cargo audit for the nightly close.
class IberiaCargoAuditRater {
public:
    explicit IberiaCargoAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoAuditInput& in) const;
    double rateReserveForPeril(const IberiaCargoAuditInput& in) const;
    double rateDiscountByClass(const IberiaCargoAuditInput& in) const;
    double rateDiscountByRoute(const IberiaCargoAuditInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoAuditInput& in) const;
    double rateBrokerageByClass(const IberiaCargoAuditInput& in) const;
    double rateSurchargeByAge(const IberiaCargoAuditInput& in) const;
    double rateExcessByClass(const IberiaCargoAuditInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoAuditInput& in) const;
    double rateDiscountForTerm(const IberiaCargoAuditInput& in) const;
    double rateBrokerage(const IberiaCargoAuditInput& in) const;
    double rateCommission(const IberiaCargoAuditInput& in) const;
    double rateReserve(const IberiaCargoAuditInput& in) const;
    std::vector<std::string> validate(const IberiaCargoAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
