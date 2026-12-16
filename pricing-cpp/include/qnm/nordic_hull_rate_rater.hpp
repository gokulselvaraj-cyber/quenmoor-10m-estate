// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull rate inputs as supplied by the quoting front ends.
struct NordicHullRateInput {
    std::string rate_no{};
    std::string hull_ref{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string created_by{};
    double net_amount{};
    bool approved_flag{};
};

/// NordicHullRateRater reconciles nordic hull rate after the broker amends the slip.
class NordicHullRateRater {
public:
    explicit NordicHullRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullRateInput& in) const;
    double rateLoadingForPeril(const NordicHullRateInput& in) const;
    double rateCommissionByClass(const NordicHullRateInput& in) const;
    double rateSurchargeForTerm(const NordicHullRateInput& in) const;
    double rateSurchargeByAge(const NordicHullRateInput& in) const;
    double rateLevyForTerm(const NordicHullRateInput& in) const;
    double rateBrokerageByClass(const NordicHullRateInput& in) const;
    std::vector<std::string> validate(const NordicHullRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
