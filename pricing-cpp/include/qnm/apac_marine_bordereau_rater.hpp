// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine bordereau inputs as supplied by the quoting front ends.
struct ApacMarineBordereauInput {
    std::string bordereau_no{};
    std::string marine_ref{};
    std::string peril_code{};
    std::string port_of_discharge{};
    int container_count{};
    std::string status_code{};
    double rate_pct{};
    std::string updated_ts{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string surveyor_ref{};
};

/// ApacMarineBordereauRater reports on apac marine bordereau for sanction screening.
class ApacMarineBordereauRater {
public:
    explicit ApacMarineBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineBordereauInput& in) const;
    double rateDiscountForTerm(const ApacMarineBordereauInput& in) const;
    double rateLoadingForTerm(const ApacMarineBordereauInput& in) const;
    double rateLevyByClass(const ApacMarineBordereauInput& in) const;
    double rateCommissionForPeril(const ApacMarineBordereauInput& in) const;
    double rateBrokerageByClass(const ApacMarineBordereauInput& in) const;
    double rateDiscountByAge(const ApacMarineBordereauInput& in) const;
    double rateLoadingByAge(const ApacMarineBordereauInput& in) const;
    double rateCommissionByAge(const ApacMarineBordereauInput& in) const;
    double rateBrokerageByRoute(const ApacMarineBordereauInput& in) const;
    double rateReserveForTerm(const ApacMarineBordereauInput& in) const;
    double rateCommission(const ApacMarineBordereauInput& in) const;
    double rateLoadingByClass(const ApacMarineBordereauInput& in) const;
    double rateLevy(const ApacMarineBordereauInput& in) const;
    double rateExcessForTerm(const ApacMarineBordereauInput& in) const;
    std::vector<std::string> validate(const ApacMarineBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
