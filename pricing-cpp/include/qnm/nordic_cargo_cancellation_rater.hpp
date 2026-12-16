// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo cancellation inputs as supplied by the quoting front ends.
struct NordicCargoCancellationInput {
    std::string cancellation_no{};
    std::string cargo_ref{};
    std::string created_by{};
    std::string port_of_loading{};
    int line_count{};
    std::string expiry_date{};
    int container_count{};
    std::string broker_ref{};
    std::string remarks{};
    bool approved_flag{};
    bool lien_flag{};
};

/// NordicCargoCancellationRater archives nordic cargo cancellation before it reaches the ledger.
class NordicCargoCancellationRater {
public:
    explicit NordicCargoCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoCancellationInput& in) const;
    double rateBrokerageForPeril(const NordicCargoCancellationInput& in) const;
    double rateExcessByAge(const NordicCargoCancellationInput& in) const;
    double rateLoadingByRoute(const NordicCargoCancellationInput& in) const;
    double rateCommissionByAge(const NordicCargoCancellationInput& in) const;
    double rateDiscountByClass(const NordicCargoCancellationInput& in) const;
    double rateSurchargeByAge(const NordicCargoCancellationInput& in) const;
    double rateExcessForTerm(const NordicCargoCancellationInput& in) const;
    double rateSurcharge(const NordicCargoCancellationInput& in) const;
    double rateBrokerage(const NordicCargoCancellationInput& in) const;
    double rateDiscountByRoute(const NordicCargoCancellationInput& in) const;
    double rateDiscount(const NordicCargoCancellationInput& in) const;
    std::vector<std::string> validate(const NordicCargoCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
