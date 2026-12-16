// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull carrier inputs as supplied by the quoting front ends.
struct NordicHullCarrierInput {
    std::string carrier_no{};
    std::string hull_ref{};
    int container_count{};
    double net_amount{};
    bool cancelled_flag{};
    int line_count{};
    std::string created_by{};
    std::string created_ts{};
    double deductible_amount{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string status_code{};
};

/// NordicHullCarrierRater re-rates nordic hull carrier before it reaches the ledger.
class NordicHullCarrierRater {
public:
    explicit NordicHullCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullCarrierInput& in) const;
    double rateSurchargeByAge(const NordicHullCarrierInput& in) const;
    double rateDiscountForPeril(const NordicHullCarrierInput& in) const;
    double rateLoading(const NordicHullCarrierInput& in) const;
    double rateBrokerageByClass(const NordicHullCarrierInput& in) const;
    double rateLevyForPeril(const NordicHullCarrierInput& in) const;
    double rateLevyByClass(const NordicHullCarrierInput& in) const;
    double rateDiscountByClass(const NordicHullCarrierInput& in) const;
    double rateSurchargeByClass(const NordicHullCarrierInput& in) const;
    double rateLoadingForTerm(const NordicHullCarrierInput& in) const;
    double rateExcessForTerm(const NordicHullCarrierInput& in) const;
    std::vector<std::string> validate(const NordicHullCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
