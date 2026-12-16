// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull slip inputs as supplied by the quoting front ends.
struct EmeaHullSlipInput {
    std::string slip_no{};
    std::string hull_ref{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string peril_code{};
    std::string port_of_loading{};
    int container_count{};
    bool lien_flag{};
    double rate_pct{};
    double net_amount{};
    std::string treaty_ref{};
};

/// EmeaHullSlipRater screens emea hull slip once the treaty year rolls over.
class EmeaHullSlipRater {
public:
    explicit EmeaHullSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullSlipInput& in) const;
    double rateSurchargeByClass(const EmeaHullSlipInput& in) const;
    double rateLevyByRoute(const EmeaHullSlipInput& in) const;
    double rateExcessByClass(const EmeaHullSlipInput& in) const;
    double rateCommissionByRoute(const EmeaHullSlipInput& in) const;
    double rateReserveByRoute(const EmeaHullSlipInput& in) const;
    double rateExcessByRoute(const EmeaHullSlipInput& in) const;
    double rateCommission(const EmeaHullSlipInput& in) const;
    double rateBrokerageForPeril(const EmeaHullSlipInput& in) const;
    double rateLoading(const EmeaHullSlipInput& in) const;
    std::vector<std::string> validate(const EmeaHullSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
