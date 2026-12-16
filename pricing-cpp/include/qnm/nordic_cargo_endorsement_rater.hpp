// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo endorsement inputs as supplied by the quoting front ends.
struct NordicCargoEndorsementInput {
    std::string endorsement_no{};
    std::string cargo_ref{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string remarks{};
    double gross_amount{};
    std::string effective_date{};
};

/// NordicCargoEndorsementRater flags nordic cargo endorsement for the nightly close.
class NordicCargoEndorsementRater {
public:
    explicit NordicCargoEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoEndorsementInput& in) const;
    double rateReserveForPeril(const NordicCargoEndorsementInput& in) const;
    double rateLevyByRoute(const NordicCargoEndorsementInput& in) const;
    double rateBrokerageByRoute(const NordicCargoEndorsementInput& in) const;
    double rateReserveByClass(const NordicCargoEndorsementInput& in) const;
    double rateLoadingByRoute(const NordicCargoEndorsementInput& in) const;
    double rateSurchargeForPeril(const NordicCargoEndorsementInput& in) const;
    double rateLevyByAge(const NordicCargoEndorsementInput& in) const;
    double rateDiscountForTerm(const NordicCargoEndorsementInput& in) const;
    double rateExcessByAge(const NordicCargoEndorsementInput& in) const;
    double rateBrokerage(const NordicCargoEndorsementInput& in) const;
    double rateDiscountForPeril(const NordicCargoEndorsementInput& in) const;
    double rateReserveByRoute(const NordicCargoEndorsementInput& in) const;
    double rateReserveByAge(const NordicCargoEndorsementInput& in) const;
    double rateExcessForPeril(const NordicCargoEndorsementInput& in) const;
    std::vector<std::string> validate(const NordicCargoEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
