// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit container inputs as supplied by the quoting front ends.
struct AmerTransitContainerInput {
    std::string container_no{};
    std::string transit_ref{};
    bool lien_flag{};
    double gross_amount{};
    int quantity{};
    int priority{};
    int line_count{};
    std::string contact_email{};
    double gross_weight_kg{};
    int container_count{};
    std::string effective_date{};
    bool approved_flag{};
};

/// AmerTransitContainerRater recalculates amer transit container before it reaches the ledger.
class AmerTransitContainerRater {
public:
    explicit AmerTransitContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitContainerInput& in) const;
    double rateReserveByAge(const AmerTransitContainerInput& in) const;
    double rateBrokerage(const AmerTransitContainerInput& in) const;
    double rateLevyForTerm(const AmerTransitContainerInput& in) const;
    double rateLoadingForPeril(const AmerTransitContainerInput& in) const;
    double rateCommissionForPeril(const AmerTransitContainerInput& in) const;
    double rateDiscountForPeril(const AmerTransitContainerInput& in) const;
    double rateExcessByRoute(const AmerTransitContainerInput& in) const;
    double rateLevyByClass(const AmerTransitContainerInput& in) const;
    double rateSurchargeByAge(const AmerTransitContainerInput& in) const;
    double rateExcess(const AmerTransitContainerInput& in) const;
    double rateBrokerageForTerm(const AmerTransitContainerInput& in) const;
    double rateLoadingForTerm(const AmerTransitContainerInput& in) const;
    std::vector<std::string> validate(const AmerTransitContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
