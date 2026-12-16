// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance limit inputs as supplied by the quoting front ends.
struct NordicReinsuranceLimitInput {
    std::string limit_no{};
    std::string reinsurance_ref{};
    std::string voyage_ref{};
    std::string remarks{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string country_code{};
    std::string created_ts{};
    std::string contact_email{};
    std::string expiry_date{};
    double exposure_amount{};
};

/// NordicReinsuranceLimitRater posts nordic reinsurance limit before it reaches the ledger.
class NordicReinsuranceLimitRater {
public:
    explicit NordicReinsuranceLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceLimitInput& in) const;
    double rateDiscountForPeril(const NordicReinsuranceLimitInput& in) const;
    double rateExcessByClass(const NordicReinsuranceLimitInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceLimitInput& in) const;
    double rateSurchargeByAge(const NordicReinsuranceLimitInput& in) const;
    double rateLevyForTerm(const NordicReinsuranceLimitInput& in) const;
    double rateDiscountByRoute(const NordicReinsuranceLimitInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceLimitInput& in) const;
    double rateBrokerageForPeril(const NordicReinsuranceLimitInput& in) const;
    double rateBrokerage(const NordicReinsuranceLimitInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceLimitInput& in) const;
    double rateLevyByClass(const NordicReinsuranceLimitInput& in) const;
    double rateLevyByAge(const NordicReinsuranceLimitInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
