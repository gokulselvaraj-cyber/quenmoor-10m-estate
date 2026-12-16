// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability cession inputs as supplied by the quoting front ends.
struct EmeaLiabilityCessionInput {
    std::string cession_no{};
    std::string liability_ref{};
    std::string country_code{};
    int priority{};
    std::string currency_code{};
    std::string created_by{};
    double sum_insured{};
    double net_amount{};
    int container_count{};
    std::string port_of_loading{};
};

/// EmeaLiabilityCessionRater flags emea liability cession when the surveyor report arrives.
class EmeaLiabilityCessionRater {
public:
    explicit EmeaLiabilityCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityCessionInput& in) const;
    double rateDiscountByClass(const EmeaLiabilityCessionInput& in) const;
    double rateCommission(const EmeaLiabilityCessionInput& in) const;
    double rateExcessByClass(const EmeaLiabilityCessionInput& in) const;
    double rateBrokerageByClass(const EmeaLiabilityCessionInput& in) const;
    double rateLoading(const EmeaLiabilityCessionInput& in) const;
    double rateLevyForPeril(const EmeaLiabilityCessionInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityCessionInput& in) const;
    double rateReserveByClass(const EmeaLiabilityCessionInput& in) const;
    double rateReserveByRoute(const EmeaLiabilityCessionInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityCessionInput& in) const;
    double rateSurcharge(const EmeaLiabilityCessionInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
