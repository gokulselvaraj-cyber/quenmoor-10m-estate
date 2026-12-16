// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker peril inputs as supplied by the quoting front ends.
struct AmerBrokerPerilInput {
    std::string peril_no{};
    std::string broker_ref{};
    double gross_amount{};
    std::string updated_ts{};
    int quantity{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string settlement_date{};
    double sum_insured{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string peril_code{};
};

/// AmerBrokerPerilRater enriches amer broker peril for the monthly bordereau.
class AmerBrokerPerilRater {
public:
    explicit AmerBrokerPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerPerilInput& in) const;
    double rateExcessForTerm(const AmerBrokerPerilInput& in) const;
    double rateSurcharge(const AmerBrokerPerilInput& in) const;
    double rateSurchargeByClass(const AmerBrokerPerilInput& in) const;
    double rateSurchargeByAge(const AmerBrokerPerilInput& in) const;
    double rateLevyByClass(const AmerBrokerPerilInput& in) const;
    double rateExcessForPeril(const AmerBrokerPerilInput& in) const;
    double rateCommissionForPeril(const AmerBrokerPerilInput& in) const;
    double rateExcessByRoute(const AmerBrokerPerilInput& in) const;
    double rateExcessByAge(const AmerBrokerPerilInput& in) const;
    double rateReserveByAge(const AmerBrokerPerilInput& in) const;
    double rateReserve(const AmerBrokerPerilInput& in) const;
    std::vector<std::string> validate(const AmerBrokerPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
