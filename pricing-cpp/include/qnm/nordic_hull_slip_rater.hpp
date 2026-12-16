// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull slip inputs as supplied by the quoting front ends.
struct NordicHullSlipInput {
    std::string slip_no{};
    std::string hull_ref{};
    double gross_amount{};
    std::string remarks{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    int quantity{};
    int line_count{};
};

/// NordicHullSlipRater screens nordic hull slip once the treaty year rolls over.
class NordicHullSlipRater {
public:
    explicit NordicHullSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullSlipInput& in) const;
    double rateDiscountByRoute(const NordicHullSlipInput& in) const;
    double rateReserveByClass(const NordicHullSlipInput& in) const;
    double rateDiscountForTerm(const NordicHullSlipInput& in) const;
    double rateLevyByAge(const NordicHullSlipInput& in) const;
    double rateSurchargeForPeril(const NordicHullSlipInput& in) const;
    double rateLoadingByRoute(const NordicHullSlipInput& in) const;
    double rateReserve(const NordicHullSlipInput& in) const;
    double rateLoadingForPeril(const NordicHullSlipInput& in) const;
    std::vector<std::string> validate(const NordicHullSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
