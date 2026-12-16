// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine reconciliation inputs as supplied by the quoting front ends.
struct GulfMarineReconciliationInput {
    std::string reconciliation_no{};
    std::string marine_ref{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string created_by{};
    std::string insured_name{};
    bool lien_flag{};
    std::string contact_email{};
    double reserve_amount{};
    double tax_amount{};
    std::string country_code{};
};

/// GulfMarineReconciliationRater archives gulf marine reconciliation for sanction screening.
class GulfMarineReconciliationRater {
public:
    explicit GulfMarineReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineReconciliationInput& in) const;
    double rateReserveByRoute(const GulfMarineReconciliationInput& in) const;
    double rateExcessByAge(const GulfMarineReconciliationInput& in) const;
    double rateBrokerageForPeril(const GulfMarineReconciliationInput& in) const;
    double rateSurchargeForPeril(const GulfMarineReconciliationInput& in) const;
    double rateReserveForPeril(const GulfMarineReconciliationInput& in) const;
    double rateCommissionForTerm(const GulfMarineReconciliationInput& in) const;
    double rateReserveForTerm(const GulfMarineReconciliationInput& in) const;
    double rateLevyByClass(const GulfMarineReconciliationInput& in) const;
    double rateDiscount(const GulfMarineReconciliationInput& in) const;
    double rateLoadingByRoute(const GulfMarineReconciliationInput& in) const;
    double rateExcessByClass(const GulfMarineReconciliationInput& in) const;
    double rateExcessForPeril(const GulfMarineReconciliationInput& in) const;
    double rateLoadingForTerm(const GulfMarineReconciliationInput& in) const;
    double rateSurchargeByClass(const GulfMarineReconciliationInput& in) const;
    std::vector<std::string> validate(const GulfMarineReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
