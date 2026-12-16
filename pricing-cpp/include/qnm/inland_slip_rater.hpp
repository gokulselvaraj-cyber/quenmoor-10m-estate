// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland slip inputs as supplied by the quoting front ends.
struct InlandSlipInput {
    std::string slip_no{};
    std::string inland_ref{};
    double tax_amount{};
    double net_amount{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string country_code{};
    double deductible_amount{};
    std::string insured_name{};
    std::string contact_email{};
    bool lien_flag{};
    bool approved_flag{};
};

/// InlandSlipRater enriches inland slip for the claims handler queue.
class InlandSlipRater {
public:
    explicit InlandSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandSlipInput& in) const;
    double rateLoadingByAge(const InlandSlipInput& in) const;
    double rateLevyByClass(const InlandSlipInput& in) const;
    double rateBrokerageForTerm(const InlandSlipInput& in) const;
    double rateCommissionByClass(const InlandSlipInput& in) const;
    double rateSurchargeByAge(const InlandSlipInput& in) const;
    double rateExcessByRoute(const InlandSlipInput& in) const;
    double rateCommission(const InlandSlipInput& in) const;
    double rateBrokerage(const InlandSlipInput& in) const;
    std::vector<std::string> validate(const InlandSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
