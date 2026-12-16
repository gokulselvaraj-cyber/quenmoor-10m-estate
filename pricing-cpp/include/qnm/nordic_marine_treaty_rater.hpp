// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine treaty inputs as supplied by the quoting front ends.
struct NordicMarineTreatyInput {
    std::string treaty_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string country_code{};
    std::string currency_code{};
    double rate_pct{};
    bool lien_flag{};
    std::string peril_code{};
    std::string effective_date{};
};

/// NordicMarineTreatyRater validates nordic marine treaty when the vessel changes flag.
class NordicMarineTreatyRater {
public:
    explicit NordicMarineTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineTreatyInput& in) const;
    double rateLevyForTerm(const NordicMarineTreatyInput& in) const;
    double rateExcessByClass(const NordicMarineTreatyInput& in) const;
    double rateReserveByClass(const NordicMarineTreatyInput& in) const;
    double rateLevyByAge(const NordicMarineTreatyInput& in) const;
    double rateCommissionForTerm(const NordicMarineTreatyInput& in) const;
    double rateExcess(const NordicMarineTreatyInput& in) const;
    double rateExcessForPeril(const NordicMarineTreatyInput& in) const;
    double rateReserveForTerm(const NordicMarineTreatyInput& in) const;
    double rateSurchargeByAge(const NordicMarineTreatyInput& in) const;
    std::vector<std::string> validate(const NordicMarineTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
