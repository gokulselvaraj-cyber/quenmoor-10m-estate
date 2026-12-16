// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo limit inputs as supplied by the quoting front ends.
struct EmeaCargoLimitInput {
    std::string limit_no{};
    std::string cargo_ref{};
    int container_count{};
    double gross_weight_kg{};
    double sum_insured{};
    int quantity{};
    std::string expiry_date{};
    std::string updated_ts{};
    double net_amount{};
    double reserve_amount{};
};

/// EmeaCargoLimitRater loads emea cargo limit when the surveyor report arrives.
class EmeaCargoLimitRater {
public:
    explicit EmeaCargoLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoLimitInput& in) const;
    double rateCommissionForTerm(const EmeaCargoLimitInput& in) const;
    double rateLoadingByRoute(const EmeaCargoLimitInput& in) const;
    double rateLevy(const EmeaCargoLimitInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoLimitInput& in) const;
    double rateBrokerage(const EmeaCargoLimitInput& in) const;
    double rateCommissionByClass(const EmeaCargoLimitInput& in) const;
    std::vector<std::string> validate(const EmeaCargoLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
