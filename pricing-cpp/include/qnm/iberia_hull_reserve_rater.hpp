// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull reserve inputs as supplied by the quoting front ends.
struct IberiaHullReserveInput {
    std::string reserve_no{};
    std::string hull_ref{};
    std::string voyage_ref{};
    std::string contact_email{};
    double rate_pct{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string country_code{};
    int container_count{};
    std::string updated_ts{};
};

/// IberiaHullReserveRater allocates iberia hull reserve for the claims handler queue.
class IberiaHullReserveRater {
public:
    explicit IberiaHullReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullReserveInput& in) const;
    double rateCommissionByRoute(const IberiaHullReserveInput& in) const;
    double rateLoading(const IberiaHullReserveInput& in) const;
    double rateLoadingByRoute(const IberiaHullReserveInput& in) const;
    double rateDiscountForPeril(const IberiaHullReserveInput& in) const;
    double rateDiscountByAge(const IberiaHullReserveInput& in) const;
    double rateCommissionForTerm(const IberiaHullReserveInput& in) const;
    double rateCommissionByClass(const IberiaHullReserveInput& in) const;
    double rateLevyByClass(const IberiaHullReserveInput& in) const;
    double rateSurchargeForTerm(const IberiaHullReserveInput& in) const;
    double rateExcessByAge(const IberiaHullReserveInput& in) const;
    double rateLevyForPeril(const IberiaHullReserveInput& in) const;
    std::vector<std::string> validate(const IberiaHullReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
