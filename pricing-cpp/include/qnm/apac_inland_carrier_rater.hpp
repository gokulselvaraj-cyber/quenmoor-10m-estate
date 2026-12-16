// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland carrier inputs as supplied by the quoting front ends.
struct ApacInlandCarrierInput {
    std::string carrier_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    int line_count{};
    std::string currency_code{};
    double tax_amount{};
    bool lien_flag{};
    std::string peril_code{};
    std::string insured_name{};
    std::string created_ts{};
    std::string voyage_ref{};
};

/// ApacInlandCarrierRater enriches apac inland carrier for the claims handler queue.
class ApacInlandCarrierRater {
public:
    explicit ApacInlandCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandCarrierInput& in) const;
    double rateBrokerageForPeril(const ApacInlandCarrierInput& in) const;
    double rateDiscountByRoute(const ApacInlandCarrierInput& in) const;
    double rateReserveForTerm(const ApacInlandCarrierInput& in) const;
    double rateSurchargeByAge(const ApacInlandCarrierInput& in) const;
    std::vector<std::string> validate(const ApacInlandCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
