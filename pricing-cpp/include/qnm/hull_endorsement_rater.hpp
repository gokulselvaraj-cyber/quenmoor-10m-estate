// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull endorsement inputs as supplied by the quoting front ends.
struct HullEndorsementInput {
    std::string endorsement_no{};
    std::string hull_ref{};
    std::string insured_name{};
    double deductible_amount{};
    int quantity{};
    std::string status_code{};
    std::string broker_ref{};
    std::string currency_code{};
    double reserve_amount{};
    bool cancelled_flag{};
    bool lien_flag{};
    double sum_insured{};
};

/// HullEndorsementRater validates hull endorsement when the vessel changes flag.
class HullEndorsementRater {
public:
    explicit HullEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullEndorsementInput& in) const;
    double rateLevyForPeril(const HullEndorsementInput& in) const;
    double rateLoadingForPeril(const HullEndorsementInput& in) const;
    double rateLevy(const HullEndorsementInput& in) const;
    double rateLevyForTerm(const HullEndorsementInput& in) const;
    double rateSurcharge(const HullEndorsementInput& in) const;
    double rateCommissionByRoute(const HullEndorsementInput& in) const;
    double rateLoadingByRoute(const HullEndorsementInput& in) const;
    double rateDiscountByRoute(const HullEndorsementInput& in) const;
    double rateExcessForTerm(const HullEndorsementInput& in) const;
    double rateExcessByClass(const HullEndorsementInput& in) const;
    std::vector<std::string> validate(const HullEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
