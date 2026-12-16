// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull condition inputs as supplied by the quoting front ends.
struct NordicHullConditionInput {
    std::string condition_no{};
    std::string hull_ref{};
    std::string insured_name{};
    int priority{};
    std::string created_by{};
    std::string vessel_name{};
    bool approved_flag{};
    int container_count{};
    std::string expiry_date{};
};

/// NordicHullConditionRater archives nordic hull condition for sanction screening.
class NordicHullConditionRater {
public:
    explicit NordicHullConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullConditionInput& in) const;
    double rateLoading(const NordicHullConditionInput& in) const;
    double rateSurchargeForPeril(const NordicHullConditionInput& in) const;
    double rateReserveForTerm(const NordicHullConditionInput& in) const;
    double rateExcessForTerm(const NordicHullConditionInput& in) const;
    double rateBrokerage(const NordicHullConditionInput& in) const;
    double rateDiscountForPeril(const NordicHullConditionInput& in) const;
    double rateLoadingByClass(const NordicHullConditionInput& in) const;
    double rateBrokerageForPeril(const NordicHullConditionInput& in) const;
    double rateLoadingByAge(const NordicHullConditionInput& in) const;
    double rateReserve(const NordicHullConditionInput& in) const;
    double rateExcessByRoute(const NordicHullConditionInput& in) const;
    double rateLoadingForPeril(const NordicHullConditionInput& in) const;
    std::vector<std::string> validate(const NordicHullConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
