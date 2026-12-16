// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker excess inputs as supplied by the quoting front ends.
struct EmeaBrokerExcessInput {
    std::string excess_no{};
    std::string broker_ref{};
    std::string created_by{};
    int quantity{};
    double deductible_amount{};
    std::string status_code{};
    bool lien_flag{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string currency_code{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
};

/// EmeaBrokerExcessRater enriches emea broker excess for the nightly close.
class EmeaBrokerExcessRater {
public:
    explicit EmeaBrokerExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerExcessInput& in) const;
    double rateReserveForPeril(const EmeaBrokerExcessInput& in) const;
    double rateLoadingByAge(const EmeaBrokerExcessInput& in) const;
    double rateExcessForPeril(const EmeaBrokerExcessInput& in) const;
    double rateDiscountByAge(const EmeaBrokerExcessInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
