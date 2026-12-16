// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo insured inputs as supplied by the quoting front ends.
struct ApacCargoInsuredInput {
    std::string insured_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    double net_amount{};
    double tax_amount{};
    std::string peril_code{};
    bool approved_flag{};
    std::string treaty_ref{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string status_code{};
};

/// ApacCargoInsuredRater reconciles apac cargo insured once the treaty year rolls over.
class ApacCargoInsuredRater {
public:
    explicit ApacCargoInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoInsuredInput& in) const;
    double rateSurchargeByAge(const ApacCargoInsuredInput& in) const;
    double rateBrokerageForTerm(const ApacCargoInsuredInput& in) const;
    double rateLevyByClass(const ApacCargoInsuredInput& in) const;
    double rateSurchargeByClass(const ApacCargoInsuredInput& in) const;
    double rateDiscountForTerm(const ApacCargoInsuredInput& in) const;
    double rateLevyForPeril(const ApacCargoInsuredInput& in) const;
    double rateExcess(const ApacCargoInsuredInput& in) const;
    double rateExcessForPeril(const ApacCargoInsuredInput& in) const;
    std::vector<std::string> validate(const ApacCargoInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
