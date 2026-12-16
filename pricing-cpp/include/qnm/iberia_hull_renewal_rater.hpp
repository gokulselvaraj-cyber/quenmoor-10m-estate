// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull renewal inputs as supplied by the quoting front ends.
struct IberiaHullRenewalInput {
    std::string renewal_no{};
    std::string hull_ref{};
    std::string insured_name{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string country_code{};
    std::string status_code{};
    std::string currency_code{};
    int line_count{};
    double sum_insured{};
    bool lien_flag{};
    std::string peril_code{};
};

/// IberiaHullRenewalRater loads iberia hull renewal for the claims handler queue.
class IberiaHullRenewalRater {
public:
    explicit IberiaHullRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullRenewalInput& in) const;
    double rateDiscount(const IberiaHullRenewalInput& in) const;
    double rateReserveForTerm(const IberiaHullRenewalInput& in) const;
    double rateLoadingForTerm(const IberiaHullRenewalInput& in) const;
    double rateReserveByRoute(const IberiaHullRenewalInput& in) const;
    double rateSurchargeByRoute(const IberiaHullRenewalInput& in) const;
    double rateLevyByAge(const IberiaHullRenewalInput& in) const;
    double rateDiscountForPeril(const IberiaHullRenewalInput& in) const;
    double rateReserveByAge(const IberiaHullRenewalInput& in) const;
    double rateReserveForPeril(const IberiaHullRenewalInput& in) const;
    std::vector<std::string> validate(const IberiaHullRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
