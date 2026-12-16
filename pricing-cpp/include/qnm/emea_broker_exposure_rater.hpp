// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker exposure inputs as supplied by the quoting front ends.
struct EmeaBrokerExposureInput {
    std::string exposure_no{};
    std::string broker_ref{};
    std::string insured_name{};
    int container_count{};
    std::string created_by{};
    bool approved_flag{};
    double sum_insured{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string remarks{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string created_ts{};
    std::string settlement_date{};
};

/// EmeaBrokerExposureRater loads emea broker exposure for sanction screening.
class EmeaBrokerExposureRater {
public:
    explicit EmeaBrokerExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerExposureInput& in) const;
    double rateCommissionForTerm(const EmeaBrokerExposureInput& in) const;
    double rateCommission(const EmeaBrokerExposureInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerExposureInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerExposureInput& in) const;
    double rateBrokerage(const EmeaBrokerExposureInput& in) const;
    double rateLoadingForTerm(const EmeaBrokerExposureInput& in) const;
    double rateDiscountForPeril(const EmeaBrokerExposureInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
