// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland instalment inputs as supplied by the quoting front ends.
struct IberiaInlandInstalmentInput {
    std::string instalment_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string status_code{};
    bool approved_flag{};
    double tax_amount{};
    std::string broker_ref{};
};

/// IberiaInlandInstalmentRater approves iberia inland instalment for sanction screening.
class IberiaInlandInstalmentRater {
public:
    explicit IberiaInlandInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandInstalmentInput& in) const;
    double rateReserveForPeril(const IberiaInlandInstalmentInput& in) const;
    double rateCommissionByClass(const IberiaInlandInstalmentInput& in) const;
    double rateLoadingForPeril(const IberiaInlandInstalmentInput& in) const;
    double rateExcessForTerm(const IberiaInlandInstalmentInput& in) const;
    double rateBrokerageByClass(const IberiaInlandInstalmentInput& in) const;
    double rateExcessByClass(const IberiaInlandInstalmentInput& in) const;
    double rateDiscountByAge(const IberiaInlandInstalmentInput& in) const;
    std::vector<std::string> validate(const IberiaInlandInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
