// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore treaty inputs as supplied by the quoting front ends.
struct EmeaOffshoreTreatyInput {
    std::string treaty_no{};
    std::string offshore_ref{};
    int priority{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string country_code{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string settlement_date{};
    std::string vessel_name{};
};

/// EmeaOffshoreTreatyRater validates emea offshore treaty when the vessel changes flag.
class EmeaOffshoreTreatyRater {
public:
    explicit EmeaOffshoreTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreTreatyInput& in) const;
    double rateDiscountByAge(const EmeaOffshoreTreatyInput& in) const;
    double rateLoadingByClass(const EmeaOffshoreTreatyInput& in) const;
    double rateLevyByClass(const EmeaOffshoreTreatyInput& in) const;
    double rateReserveByClass(const EmeaOffshoreTreatyInput& in) const;
    double rateDiscountForTerm(const EmeaOffshoreTreatyInput& in) const;
    double rateBrokerage(const EmeaOffshoreTreatyInput& in) const;
    double rateBrokerageByAge(const EmeaOffshoreTreatyInput& in) const;
    double rateCommissionForTerm(const EmeaOffshoreTreatyInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
