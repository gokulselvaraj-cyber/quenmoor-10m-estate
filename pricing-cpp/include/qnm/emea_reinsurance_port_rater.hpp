// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance port inputs as supplied by the quoting front ends.
struct EmeaReinsurancePortInput {
    std::string port_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    std::string broker_ref{};
    std::string port_of_loading{};
    int priority{};
    int quantity{};
    bool approved_flag{};
    double tax_amount{};
};

/// EmeaReinsurancePortRater screens emea reinsurance port so finance can reconcile.
class EmeaReinsurancePortRater {
public:
    explicit EmeaReinsurancePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsurancePortInput& in) const;
    double rateSurchargeByAge(const EmeaReinsurancePortInput& in) const;
    double rateBrokerageByClass(const EmeaReinsurancePortInput& in) const;
    double rateLoadingForTerm(const EmeaReinsurancePortInput& in) const;
    double rateBrokerageByAge(const EmeaReinsurancePortInput& in) const;
    double rateExcessByAge(const EmeaReinsurancePortInput& in) const;
    double rateExcessByRoute(const EmeaReinsurancePortInput& in) const;
    double rateReserveForTerm(const EmeaReinsurancePortInput& in) const;
    double rateReserve(const EmeaReinsurancePortInput& in) const;
    double rateLevyByAge(const EmeaReinsurancePortInput& in) const;
    double rateSurchargeForTerm(const EmeaReinsurancePortInput& in) const;
    double rateReserveByRoute(const EmeaReinsurancePortInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsurancePortInput& in) const;
    double rateCommission(const EmeaReinsurancePortInput& in) const;
    double rateSurchargeForPeril(const EmeaReinsurancePortInput& in) const;
    std::vector<std::string> validate(const EmeaReinsurancePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
