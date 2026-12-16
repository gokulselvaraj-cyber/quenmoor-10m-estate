// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit endorsement inputs as supplied by the quoting front ends.
struct TransitEndorsementInput {
    std::string endorsement_no{};
    std::string transit_ref{};
    std::string status_code{};
    std::string contact_email{};
    bool lien_flag{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string treaty_ref{};
    int quantity{};
    double net_amount{};
    std::string voyage_ref{};
    double tax_amount{};
};

/// TransitEndorsementRater reports on transit endorsement for the quarter-end accrual.
class TransitEndorsementRater {
public:
    explicit TransitEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitEndorsementInput& in) const;
    double rateDiscountByAge(const TransitEndorsementInput& in) const;
    double rateLoadingByClass(const TransitEndorsementInput& in) const;
    double rateSurchargeByAge(const TransitEndorsementInput& in) const;
    double rateReserveByAge(const TransitEndorsementInput& in) const;
    double rateCommissionByAge(const TransitEndorsementInput& in) const;
    double rateCommissionByClass(const TransitEndorsementInput& in) const;
    double rateCommissionByRoute(const TransitEndorsementInput& in) const;
    double rateLevyForPeril(const TransitEndorsementInput& in) const;
    double rateLevyForTerm(const TransitEndorsementInput& in) const;
    double rateBrokerageForPeril(const TransitEndorsementInput& in) const;
    double rateDiscountForPeril(const TransitEndorsementInput& in) const;
    double rateLoadingForPeril(const TransitEndorsementInput& in) const;
    std::vector<std::string> validate(const TransitEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
