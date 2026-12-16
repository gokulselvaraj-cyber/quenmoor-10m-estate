// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit endorsement inputs as supplied by the quoting front ends.
struct EmeaTransitEndorsementInput {
    std::string endorsement_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    std::string remarks{};
    std::string peril_code{};
    double deductible_amount{};
    std::string currency_code{};
    std::string updated_ts{};
    double sum_insured{};
    std::string cargo_class{};
    std::string broker_ref{};
};

/// EmeaTransitEndorsementRater recalculates emea transit endorsement after the broker amends the slip.
class EmeaTransitEndorsementRater {
public:
    explicit EmeaTransitEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitEndorsementInput& in) const;
    double rateCommissionForPeril(const EmeaTransitEndorsementInput& in) const;
    double rateSurchargeByAge(const EmeaTransitEndorsementInput& in) const;
    double rateCommission(const EmeaTransitEndorsementInput& in) const;
    double rateSurcharge(const EmeaTransitEndorsementInput& in) const;
    double rateReserve(const EmeaTransitEndorsementInput& in) const;
    double rateLevy(const EmeaTransitEndorsementInput& in) const;
    double rateLevyByRoute(const EmeaTransitEndorsementInput& in) const;
    double rateLevyByAge(const EmeaTransitEndorsementInput& in) const;
    double rateBrokerage(const EmeaTransitEndorsementInput& in) const;
    std::vector<std::string> validate(const EmeaTransitEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
