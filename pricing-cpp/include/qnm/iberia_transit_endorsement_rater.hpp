// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit endorsement inputs as supplied by the quoting front ends.
struct IberiaTransitEndorsementInput {
    std::string endorsement_no{};
    std::string transit_ref{};
    std::string contact_email{};
    int line_count{};
    std::string port_of_loading{};
    bool lien_flag{};
    double tax_amount{};
    double sum_insured{};
    bool cancelled_flag{};
};

/// IberiaTransitEndorsementRater loads iberia transit endorsement for the quarter-end accrual.
class IberiaTransitEndorsementRater {
public:
    explicit IberiaTransitEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitEndorsementInput& in) const;
    double rateSurchargeForPeril(const IberiaTransitEndorsementInput& in) const;
    double rateBrokerageByClass(const IberiaTransitEndorsementInput& in) const;
    double rateReserveByAge(const IberiaTransitEndorsementInput& in) const;
    double rateSurchargeByRoute(const IberiaTransitEndorsementInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitEndorsementInput& in) const;
    double rateExcessByRoute(const IberiaTransitEndorsementInput& in) const;
    double rateDiscountByClass(const IberiaTransitEndorsementInput& in) const;
    double rateBrokerageByAge(const IberiaTransitEndorsementInput& in) const;
    double rateLevyForPeril(const IberiaTransitEndorsementInput& in) const;
    double rateLoadingForTerm(const IberiaTransitEndorsementInput& in) const;
    double rateLevyByAge(const IberiaTransitEndorsementInput& in) const;
    double rateLoadingByRoute(const IberiaTransitEndorsementInput& in) const;
    double rateCommissionForTerm(const IberiaTransitEndorsementInput& in) const;
    double rateSurchargeByClass(const IberiaTransitEndorsementInput& in) const;
    std::vector<std::string> validate(const IberiaTransitEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
