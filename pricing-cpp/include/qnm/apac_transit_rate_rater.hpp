// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit rate inputs as supplied by the quoting front ends.
struct ApacTransitRateInput {
    std::string rate_no{};
    std::string transit_ref{};
    std::string effective_date{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string peril_code{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string created_by{};
};

/// ApacTransitRateRater approves apac transit rate so finance can reconcile.
class ApacTransitRateRater {
public:
    explicit ApacTransitRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitRateInput& in) const;
    double rateReserveByAge(const ApacTransitRateInput& in) const;
    double rateBrokerageForPeril(const ApacTransitRateInput& in) const;
    double rateExcessForTerm(const ApacTransitRateInput& in) const;
    double rateExcessByRoute(const ApacTransitRateInput& in) const;
    double rateLoadingByClass(const ApacTransitRateInput& in) const;
    double rateExcess(const ApacTransitRateInput& in) const;
    double rateCommissionForPeril(const ApacTransitRateInput& in) const;
    double rateLoadingForPeril(const ApacTransitRateInput& in) const;
    double rateReserveForPeril(const ApacTransitRateInput& in) const;
    double rateLoading(const ApacTransitRateInput& in) const;
    double rateLevyForPeril(const ApacTransitRateInput& in) const;
    double rateSurchargeByAge(const ApacTransitRateInput& in) const;
    std::vector<std::string> validate(const ApacTransitRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
