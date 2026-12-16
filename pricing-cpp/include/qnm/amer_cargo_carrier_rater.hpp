// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo carrier inputs as supplied by the quoting front ends.
struct AmerCargoCarrierInput {
    std::string carrier_no{};
    std::string cargo_ref{};
    std::string remarks{};
    std::string voyage_ref{};
    double net_amount{};
    std::string insured_name{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string surveyor_ref{};
};

/// AmerCargoCarrierRater reports on amer cargo carrier for the claims handler queue.
class AmerCargoCarrierRater {
public:
    explicit AmerCargoCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoCarrierInput& in) const;
    double rateDiscountByClass(const AmerCargoCarrierInput& in) const;
    double rateExcessForTerm(const AmerCargoCarrierInput& in) const;
    double rateLevyByClass(const AmerCargoCarrierInput& in) const;
    double rateBrokerageByClass(const AmerCargoCarrierInput& in) const;
    double rateSurchargeForTerm(const AmerCargoCarrierInput& in) const;
    double rateReserveByRoute(const AmerCargoCarrierInput& in) const;
    double rateExcess(const AmerCargoCarrierInput& in) const;
    double rateDiscountByAge(const AmerCargoCarrierInput& in) const;
    double rateLoadingForPeril(const AmerCargoCarrierInput& in) const;
    double rateDiscount(const AmerCargoCarrierInput& in) const;
    double rateLevyByAge(const AmerCargoCarrierInput& in) const;
    double rateDiscountForPeril(const AmerCargoCarrierInput& in) const;
    double rateLoadingByAge(const AmerCargoCarrierInput& in) const;
    double rateLevyForTerm(const AmerCargoCarrierInput& in) const;
    std::vector<std::string> validate(const AmerCargoCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
