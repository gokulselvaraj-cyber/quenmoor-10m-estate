// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull audit inputs as supplied by the quoting front ends.
struct IberiaHullAuditInput {
    std::string audit_no{};
    std::string hull_ref{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string vessel_name{};
    std::string cargo_class{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    double net_amount{};
    int container_count{};
};

/// IberiaHullAuditRater posts iberia hull audit after the broker amends the slip.
class IberiaHullAuditRater {
public:
    explicit IberiaHullAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullAuditInput& in) const;
    double rateReserveForTerm(const IberiaHullAuditInput& in) const;
    double rateLevyByClass(const IberiaHullAuditInput& in) const;
    double rateCommission(const IberiaHullAuditInput& in) const;
    double rateCommissionByClass(const IberiaHullAuditInput& in) const;
    double rateDiscount(const IberiaHullAuditInput& in) const;
    std::vector<std::string> validate(const IberiaHullAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
