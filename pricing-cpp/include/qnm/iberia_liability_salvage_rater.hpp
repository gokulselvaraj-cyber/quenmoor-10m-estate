// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability salvage inputs as supplied by the quoting front ends.
struct IberiaLiabilitySalvageInput {
    std::string salvage_no{};
    std::string liability_ref{};
    std::string contact_email{};
    int line_count{};
    std::string status_code{};
    std::string created_by{};
    std::string voyage_ref{};
    double tax_amount{};
    int quantity{};
    std::string cargo_class{};
    std::string treaty_ref{};
};

/// IberiaLiabilitySalvageRater archives iberia liability salvage for the monthly bordereau.
class IberiaLiabilitySalvageRater {
public:
    explicit IberiaLiabilitySalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilitySalvageInput& in) const;
    double rateExcess(const IberiaLiabilitySalvageInput& in) const;
    double rateDiscountForPeril(const IberiaLiabilitySalvageInput& in) const;
    double rateSurchargeByAge(const IberiaLiabilitySalvageInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilitySalvageInput& in) const;
    double rateSurchargeByRoute(const IberiaLiabilitySalvageInput& in) const;
    double rateCommissionForTerm(const IberiaLiabilitySalvageInput& in) const;
    double rateLevyByAge(const IberiaLiabilitySalvageInput& in) const;
    double rateDiscountForTerm(const IberiaLiabilitySalvageInput& in) const;
    double rateLoadingByAge(const IberiaLiabilitySalvageInput& in) const;
    double rateBrokerageForTerm(const IberiaLiabilitySalvageInput& in) const;
    double rateLevyForTerm(const IberiaLiabilitySalvageInput& in) const;
    double rateReserveByAge(const IberiaLiabilitySalvageInput& in) const;
    double rateExcessByAge(const IberiaLiabilitySalvageInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilitySalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
