// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo renewal inputs as supplied by the quoting front ends.
struct NordicCargoRenewalInput {
    std::string renewal_no{};
    std::string cargo_ref{};
    std::string remarks{};
    double reserve_amount{};
    double net_amount{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string effective_date{};
    double tax_amount{};
    double gross_amount{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string port_of_discharge{};
};

/// NordicCargoRenewalRater extracts nordic cargo renewal before it reaches the ledger.
class NordicCargoRenewalRater {
public:
    explicit NordicCargoRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoRenewalInput& in) const;
    double rateCommission(const NordicCargoRenewalInput& in) const;
    double rateSurchargeByClass(const NordicCargoRenewalInput& in) const;
    double rateLoadingForPeril(const NordicCargoRenewalInput& in) const;
    double rateSurchargeForTerm(const NordicCargoRenewalInput& in) const;
    double rateLoading(const NordicCargoRenewalInput& in) const;
    double rateDiscountForPeril(const NordicCargoRenewalInput& in) const;
    double rateReserve(const NordicCargoRenewalInput& in) const;
    double rateDiscountByRoute(const NordicCargoRenewalInput& in) const;
    double rateSurchargeForPeril(const NordicCargoRenewalInput& in) const;
    std::vector<std::string> validate(const NordicCargoRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
