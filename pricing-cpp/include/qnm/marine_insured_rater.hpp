// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine insured inputs as supplied by the quoting front ends.
struct MarineInsuredInput {
    std::string insured_no{};
    std::string marine_ref{};
    std::string remarks{};
    std::string contact_email{};
    double rate_pct{};
    std::string treaty_ref{};
    double tax_amount{};
    int container_count{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    bool lien_flag{};
};

/// MarineInsuredRater archives marine insured so finance can reconcile.
class MarineInsuredRater {
public:
    explicit MarineInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineInsuredInput& in) const;
    double rateDiscountByAge(const MarineInsuredInput& in) const;
    double rateSurchargeByClass(const MarineInsuredInput& in) const;
    double rateCommissionForTerm(const MarineInsuredInput& in) const;
    double rateCommission(const MarineInsuredInput& in) const;
    double rateBrokerageByAge(const MarineInsuredInput& in) const;
    double rateSurchargeByAge(const MarineInsuredInput& in) const;
    double rateReserveForTerm(const MarineInsuredInput& in) const;
    std::vector<std::string> validate(const MarineInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
