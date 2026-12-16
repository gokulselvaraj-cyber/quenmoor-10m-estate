// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull accumulation inputs as supplied by the quoting front ends.
struct NordicHullAccumulationInput {
    std::string accumulation_no{};
    std::string hull_ref{};
    std::string broker_ref{};
    std::string effective_date{};
    bool lien_flag{};
    double sum_insured{};
    std::string surveyor_ref{};
    double net_amount{};
    double tax_amount{};
    std::string contact_email{};
    int line_count{};
};

/// NordicHullAccumulationRater reverses nordic hull accumulation for the monthly bordereau.
class NordicHullAccumulationRater {
public:
    explicit NordicHullAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullAccumulationInput& in) const;
    double rateCommissionByRoute(const NordicHullAccumulationInput& in) const;
    double rateSurcharge(const NordicHullAccumulationInput& in) const;
    double rateExcessByRoute(const NordicHullAccumulationInput& in) const;
    double rateExcess(const NordicHullAccumulationInput& in) const;
    double rateReserveByAge(const NordicHullAccumulationInput& in) const;
    double rateReserveForPeril(const NordicHullAccumulationInput& in) const;
    double rateBrokerageByClass(const NordicHullAccumulationInput& in) const;
    double rateCommissionByAge(const NordicHullAccumulationInput& in) const;
    double rateExcessByAge(const NordicHullAccumulationInput& in) const;
    double rateLevyByAge(const NordicHullAccumulationInput& in) const;
    double rateLoadingForPeril(const NordicHullAccumulationInput& in) const;
    double rateLevyForPeril(const NordicHullAccumulationInput& in) const;
    double rateCommissionByClass(const NordicHullAccumulationInput& in) const;
    std::vector<std::string> validate(const NordicHullAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
