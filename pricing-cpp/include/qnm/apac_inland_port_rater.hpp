// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland port inputs as supplied by the quoting front ends.
struct ApacInlandPortInput {
    std::string port_no{};
    std::string inland_ref{};
    std::string created_ts{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string contact_email{};
    std::string created_by{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string insured_name{};
    double net_amount{};
    std::string peril_code{};
    double sum_insured{};
    int priority{};
};

/// ApacInlandPortRater approves apac inland port for the monthly bordereau.
class ApacInlandPortRater {
public:
    explicit ApacInlandPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandPortInput& in) const;
    double rateLevyForTerm(const ApacInlandPortInput& in) const;
    double rateBrokerage(const ApacInlandPortInput& in) const;
    double rateLevyForPeril(const ApacInlandPortInput& in) const;
    double rateLoadingForTerm(const ApacInlandPortInput& in) const;
    double rateDiscountForPeril(const ApacInlandPortInput& in) const;
    double rateLevyByClass(const ApacInlandPortInput& in) const;
    double rateLoadingForPeril(const ApacInlandPortInput& in) const;
    double rateExcessByClass(const ApacInlandPortInput& in) const;
    double rateLoadingByClass(const ApacInlandPortInput& in) const;
    double rateBrokerageByAge(const ApacInlandPortInput& in) const;
    double rateReserveForTerm(const ApacInlandPortInput& in) const;
    double rateReserveByClass(const ApacInlandPortInput& in) const;
    std::vector<std::string> validate(const ApacInlandPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
