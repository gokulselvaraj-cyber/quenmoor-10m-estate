// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine commission inputs as supplied by the quoting front ends.
struct MarineCommissionInput {
    std::string commission_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    std::string status_code{};
    double net_amount{};
    std::string remarks{};
    bool lien_flag{};
    std::string contact_email{};
    std::string country_code{};
    double sum_insured{};
};

/// MarineCommissionRater flags marine commission before it reaches the ledger.
class MarineCommissionRater {
public:
    explicit MarineCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineCommissionInput& in) const;
    double rateLevyForPeril(const MarineCommissionInput& in) const;
    double rateDiscountByRoute(const MarineCommissionInput& in) const;
    double rateReserveForTerm(const MarineCommissionInput& in) const;
    double rateReserve(const MarineCommissionInput& in) const;
    double rateLoadingForTerm(const MarineCommissionInput& in) const;
    double rateBrokerageByRoute(const MarineCommissionInput& in) const;
    double rateExcessForPeril(const MarineCommissionInput& in) const;
    double rateBrokerageForTerm(const MarineCommissionInput& in) const;
    double rateCommissionForPeril(const MarineCommissionInput& in) const;
    std::vector<std::string> validate(const MarineCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
