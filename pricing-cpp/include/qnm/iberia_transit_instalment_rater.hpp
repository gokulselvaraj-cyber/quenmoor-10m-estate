// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit instalment inputs as supplied by the quoting front ends.
struct IberiaTransitInstalmentInput {
    std::string instalment_no{};
    std::string transit_ref{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string contact_email{};
    double gross_weight_kg{};
    double reserve_amount{};
    int quantity{};
    std::string treaty_ref{};
    double gross_amount{};
    std::string settlement_date{};
    std::string vessel_name{};
};

/// IberiaTransitInstalmentRater recalculates iberia transit instalment before it reaches the ledger.
class IberiaTransitInstalmentRater {
public:
    explicit IberiaTransitInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitInstalmentInput& in) const;
    double rateLevyForTerm(const IberiaTransitInstalmentInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitInstalmentInput& in) const;
    double rateDiscountForPeril(const IberiaTransitInstalmentInput& in) const;
    double rateSurchargeByAge(const IberiaTransitInstalmentInput& in) const;
    double rateLoading(const IberiaTransitInstalmentInput& in) const;
    double rateLevyByRoute(const IberiaTransitInstalmentInput& in) const;
    double rateCommissionForTerm(const IberiaTransitInstalmentInput& in) const;
    double rateDiscountByClass(const IberiaTransitInstalmentInput& in) const;
    double rateExcessForTerm(const IberiaTransitInstalmentInput& in) const;
    std::vector<std::string> validate(const IberiaTransitInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
