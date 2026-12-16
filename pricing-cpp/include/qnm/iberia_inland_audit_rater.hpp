// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland audit inputs as supplied by the quoting front ends.
struct IberiaInlandAuditInput {
    std::string audit_no{};
    std::string inland_ref{};
    std::string currency_code{};
    std::string contact_email{};
    std::string settlement_date{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string country_code{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string voyage_ref{};
};

/// IberiaInlandAuditRater recalculates iberia inland audit for the claims handler queue.
class IberiaInlandAuditRater {
public:
    explicit IberiaInlandAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandAuditInput& in) const;
    double rateExcessForPeril(const IberiaInlandAuditInput& in) const;
    double rateReserveByRoute(const IberiaInlandAuditInput& in) const;
    double rateCommission(const IberiaInlandAuditInput& in) const;
    double rateLoadingForPeril(const IberiaInlandAuditInput& in) const;
    double rateLevyByRoute(const IberiaInlandAuditInput& in) const;
    double rateLoadingForTerm(const IberiaInlandAuditInput& in) const;
    double rateSurchargeForTerm(const IberiaInlandAuditInput& in) const;
    double rateBrokerage(const IberiaInlandAuditInput& in) const;
    std::vector<std::string> validate(const IberiaInlandAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
