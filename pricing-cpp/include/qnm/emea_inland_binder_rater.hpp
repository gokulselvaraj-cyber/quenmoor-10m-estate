// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland binder inputs as supplied by the quoting front ends.
struct EmeaInlandBinderInput {
    std::string binder_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    double sum_insured{};
    double net_amount{};
    std::string status_code{};
};

/// EmeaInlandBinderRater archives emea inland binder when the vessel changes flag.
class EmeaInlandBinderRater {
public:
    explicit EmeaInlandBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandBinderInput& in) const;
    double rateReserveByClass(const EmeaInlandBinderInput& in) const;
    double rateLevy(const EmeaInlandBinderInput& in) const;
    double rateLevyForPeril(const EmeaInlandBinderInput& in) const;
    double rateReserveByRoute(const EmeaInlandBinderInput& in) const;
    double rateLoadingByClass(const EmeaInlandBinderInput& in) const;
    std::vector<std::string> validate(const EmeaInlandBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
