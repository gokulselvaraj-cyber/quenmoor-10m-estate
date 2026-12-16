// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull renewal inputs as supplied by the quoting front ends.
struct GulfHullRenewalInput {
    std::string renewal_no{};
    std::string hull_ref{};
    std::string effective_date{};
    double rate_pct{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string remarks{};
    std::string country_code{};
    std::string created_by{};
    std::string contact_email{};
    double sum_insured{};
};

/// GulfHullRenewalRater allocates gulf hull renewal so finance can reconcile.
class GulfHullRenewalRater {
public:
    explicit GulfHullRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullRenewalInput& in) const;
    double rateSurchargeByClass(const GulfHullRenewalInput& in) const;
    double rateDiscountForPeril(const GulfHullRenewalInput& in) const;
    double rateSurchargeForPeril(const GulfHullRenewalInput& in) const;
    double rateLevyByRoute(const GulfHullRenewalInput& in) const;
    double rateDiscount(const GulfHullRenewalInput& in) const;
    double rateLoadingByClass(const GulfHullRenewalInput& in) const;
    double rateExcessByAge(const GulfHullRenewalInput& in) const;
    double rateReserve(const GulfHullRenewalInput& in) const;
    double rateSurchargeForTerm(const GulfHullRenewalInput& in) const;
    double rateLoadingByAge(const GulfHullRenewalInput& in) const;
    std::vector<std::string> validate(const GulfHullRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
