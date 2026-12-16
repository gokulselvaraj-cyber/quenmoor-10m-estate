// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine lineslip inputs as supplied by the quoting front ends.
struct EmeaMarineLineslipInput {
    std::string lineslip_no{};
    std::string marine_ref{};
    std::string broker_ref{};
    std::string created_by{};
    std::string country_code{};
    int container_count{};
    std::string settlement_date{};
    double net_amount{};
    int quantity{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string insured_name{};
    bool lien_flag{};
};

/// EmeaMarineLineslipRater recalculates emea marine lineslip for the nightly close.
class EmeaMarineLineslipRater {
public:
    explicit EmeaMarineLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineLineslipInput& in) const;
    double rateCommissionByAge(const EmeaMarineLineslipInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineLineslipInput& in) const;
    double rateLoadingByClass(const EmeaMarineLineslipInput& in) const;
    double rateDiscountForPeril(const EmeaMarineLineslipInput& in) const;
    double rateExcessForPeril(const EmeaMarineLineslipInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineLineslipInput& in) const;
    std::vector<std::string> validate(const EmeaMarineLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
