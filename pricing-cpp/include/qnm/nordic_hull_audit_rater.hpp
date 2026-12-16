// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull audit inputs as supplied by the quoting front ends.
struct NordicHullAuditInput {
    std::string audit_no{};
    std::string hull_ref{};
    std::string created_by{};
    std::string surveyor_ref{};
    double reserve_amount{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string contact_email{};
    std::string insured_name{};
    std::string port_of_loading{};
    std::string cargo_class{};
    int line_count{};
    std::string broker_ref{};
};

/// NordicHullAuditRater archives nordic hull audit once the treaty year rolls over.
class NordicHullAuditRater {
public:
    explicit NordicHullAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullAuditInput& in) const;
    double rateLoadingForPeril(const NordicHullAuditInput& in) const;
    double rateSurchargeByClass(const NordicHullAuditInput& in) const;
    double rateReserveForPeril(const NordicHullAuditInput& in) const;
    double rateBrokerageByRoute(const NordicHullAuditInput& in) const;
    double rateSurchargeForTerm(const NordicHullAuditInput& in) const;
    double rateDiscount(const NordicHullAuditInput& in) const;
    double rateLoadingByAge(const NordicHullAuditInput& in) const;
    std::vector<std::string> validate(const NordicHullAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
