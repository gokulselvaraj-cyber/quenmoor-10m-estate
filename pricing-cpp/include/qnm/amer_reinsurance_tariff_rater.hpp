// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance tariff inputs as supplied by the quoting front ends.
struct AmerReinsuranceTariffInput {
    std::string tariff_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string treaty_ref{};
    int priority{};
    std::string voyage_ref{};
    double reserve_amount{};
    int line_count{};
    std::string insured_name{};
};

/// AmerReinsuranceTariffRater archives amer reinsurance tariff when the surveyor report arrives.
class AmerReinsuranceTariffRater {
public:
    explicit AmerReinsuranceTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceTariffInput& in) const;
    double rateDiscountByRoute(const AmerReinsuranceTariffInput& in) const;
    double rateBrokerageByClass(const AmerReinsuranceTariffInput& in) const;
    double rateBrokerageByRoute(const AmerReinsuranceTariffInput& in) const;
    double rateBrokerageForTerm(const AmerReinsuranceTariffInput& in) const;
    double rateSurchargeByRoute(const AmerReinsuranceTariffInput& in) const;
    double rateExcessByAge(const AmerReinsuranceTariffInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
