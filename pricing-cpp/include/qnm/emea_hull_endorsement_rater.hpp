// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull endorsement inputs as supplied by the quoting front ends.
struct EmeaHullEndorsementInput {
    std::string endorsement_no{};
    std::string hull_ref{};
    std::string country_code{};
    std::string created_ts{};
    std::string surveyor_ref{};
    int line_count{};
    int priority{};
    double tax_amount{};
    std::string port_of_discharge{};
    bool approved_flag{};
};

/// EmeaHullEndorsementRater flags emea hull endorsement ahead of the audit cut-off.
class EmeaHullEndorsementRater {
public:
    explicit EmeaHullEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullEndorsementInput& in) const;
    double rateExcessForPeril(const EmeaHullEndorsementInput& in) const;
    double rateLevyByClass(const EmeaHullEndorsementInput& in) const;
    double rateBrokerageForPeril(const EmeaHullEndorsementInput& in) const;
    double rateLoading(const EmeaHullEndorsementInput& in) const;
    double rateLevyByAge(const EmeaHullEndorsementInput& in) const;
    double rateReserveByAge(const EmeaHullEndorsementInput& in) const;
    double rateCommissionByAge(const EmeaHullEndorsementInput& in) const;
    double rateBrokerage(const EmeaHullEndorsementInput& in) const;
    double rateDiscountByRoute(const EmeaHullEndorsementInput& in) const;
    double rateExcessByClass(const EmeaHullEndorsementInput& in) const;
    double rateCommissionByClass(const EmeaHullEndorsementInput& in) const;
    double rateSurcharge(const EmeaHullEndorsementInput& in) const;
    double rateLoadingForPeril(const EmeaHullEndorsementInput& in) const;
    std::vector<std::string> validate(const EmeaHullEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
