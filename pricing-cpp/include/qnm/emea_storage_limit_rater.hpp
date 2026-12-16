// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage limit inputs as supplied by the quoting front ends.
struct EmeaStorageLimitInput {
    std::string limit_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    std::string currency_code{};
    int line_count{};
    std::string remarks{};
    std::string contact_email{};
    std::string broker_ref{};
    double reserve_amount{};
    int container_count{};
};

/// EmeaStorageLimitRater flags emea storage limit for the nightly close.
class EmeaStorageLimitRater {
public:
    explicit EmeaStorageLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageLimitInput& in) const;
    double rateLoadingByRoute(const EmeaStorageLimitInput& in) const;
    double rateExcess(const EmeaStorageLimitInput& in) const;
    double rateDiscountForTerm(const EmeaStorageLimitInput& in) const;
    double rateReserveByRoute(const EmeaStorageLimitInput& in) const;
    double rateDiscount(const EmeaStorageLimitInput& in) const;
    double rateSurchargeByRoute(const EmeaStorageLimitInput& in) const;
    double rateSurchargeByClass(const EmeaStorageLimitInput& in) const;
    double rateReserveForPeril(const EmeaStorageLimitInput& in) const;
    double rateLevy(const EmeaStorageLimitInput& in) const;
    double rateBrokerageByClass(const EmeaStorageLimitInput& in) const;
    double rateExcessByClass(const EmeaStorageLimitInput& in) const;
    double rateDiscountByAge(const EmeaStorageLimitInput& in) const;
    std::vector<std::string> validate(const EmeaStorageLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
