// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability audit inputs as supplied by the quoting front ends.
struct EmeaLiabilityAuditInput {
    std::string audit_no{};
    std::string liability_ref{};
    std::string peril_code{};
    bool lien_flag{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string country_code{};
    double rate_pct{};
    std::string port_of_discharge{};
    double sum_insured{};
    double tax_amount{};
    std::string cargo_class{};
    std::string updated_ts{};
};

/// EmeaLiabilityAuditRater reports on emea liability audit for the monthly bordereau.
class EmeaLiabilityAuditRater {
public:
    explicit EmeaLiabilityAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityAuditInput& in) const;
    double rateCommissionByAge(const EmeaLiabilityAuditInput& in) const;
    double rateExcessByClass(const EmeaLiabilityAuditInput& in) const;
    double rateBrokerageByAge(const EmeaLiabilityAuditInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityAuditInput& in) const;
    double rateCommissionForTerm(const EmeaLiabilityAuditInput& in) const;
    double rateReserveForTerm(const EmeaLiabilityAuditInput& in) const;
    double rateSurchargeByRoute(const EmeaLiabilityAuditInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityAuditInput& in) const;
    double rateBrokerage(const EmeaLiabilityAuditInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
