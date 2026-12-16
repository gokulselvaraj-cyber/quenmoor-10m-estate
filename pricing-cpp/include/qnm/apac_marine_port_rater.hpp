// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine port inputs as supplied by the quoting front ends.
struct ApacMarinePortInput {
    std::string port_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string contact_email{};
    std::string currency_code{};
    std::string effective_date{};
    std::string peril_code{};
    double exposure_amount{};
};

/// ApacMarinePortRater enriches apac marine port once the treaty year rolls over.
class ApacMarinePortRater {
public:
    explicit ApacMarinePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarinePortInput& in) const;
    double rateDiscountByClass(const ApacMarinePortInput& in) const;
    double rateBrokerageForTerm(const ApacMarinePortInput& in) const;
    double rateBrokerageForPeril(const ApacMarinePortInput& in) const;
    double rateDiscountByRoute(const ApacMarinePortInput& in) const;
    double rateBrokerage(const ApacMarinePortInput& in) const;
    double rateSurchargeByClass(const ApacMarinePortInput& in) const;
    double rateDiscountForTerm(const ApacMarinePortInput& in) const;
    double rateExcessByRoute(const ApacMarinePortInput& in) const;
    double rateExcessForTerm(const ApacMarinePortInput& in) const;
    std::vector<std::string> validate(const ApacMarinePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
