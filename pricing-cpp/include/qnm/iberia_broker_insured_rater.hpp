// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker insured inputs as supplied by the quoting front ends.
struct IberiaBrokerInsuredInput {
    std::string insured_no{};
    std::string broker_ref{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string peril_code{};
    int container_count{};
    double deductible_amount{};
    std::string port_of_loading{};
    double tax_amount{};
};

/// IberiaBrokerInsuredRater reverses iberia broker insured for the monthly bordereau.
class IberiaBrokerInsuredRater {
public:
    explicit IberiaBrokerInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerInsuredInput& in) const;
    double rateBrokerageByRoute(const IberiaBrokerInsuredInput& in) const;
    double rateDiscountForTerm(const IberiaBrokerInsuredInput& in) const;
    double rateReserveByAge(const IberiaBrokerInsuredInput& in) const;
    double rateLoadingForTerm(const IberiaBrokerInsuredInput& in) const;
    double rateLevy(const IberiaBrokerInsuredInput& in) const;
    double rateDiscountForPeril(const IberiaBrokerInsuredInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
