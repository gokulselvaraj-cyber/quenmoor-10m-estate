// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance excess inputs as supplied by the quoting front ends.
struct EmeaReinsuranceExcessInput {
    std::string excess_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    std::string effective_date{};
    int line_count{};
    std::string surveyor_ref{};
    double net_amount{};
    double gross_amount{};
    std::string insured_name{};
    std::string vessel_name{};
    int priority{};
    std::string country_code{};
    int container_count{};
    std::string cargo_class{};
};

/// EmeaReinsuranceExcessRater approves emea reinsurance excess for the monthly bordereau.
class EmeaReinsuranceExcessRater {
public:
    explicit EmeaReinsuranceExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceExcessInput& in) const;
    double rateLevyByRoute(const EmeaReinsuranceExcessInput& in) const;
    double rateLoading(const EmeaReinsuranceExcessInput& in) const;
    double rateLoadingByAge(const EmeaReinsuranceExcessInput& in) const;
    double rateCommission(const EmeaReinsuranceExcessInput& in) const;
    double rateExcessByRoute(const EmeaReinsuranceExcessInput& in) const;
    double rateLevyByAge(const EmeaReinsuranceExcessInput& in) const;
    double rateDiscountForPeril(const EmeaReinsuranceExcessInput& in) const;
    double rateLoadingByRoute(const EmeaReinsuranceExcessInput& in) const;
    double rateDiscountByAge(const EmeaReinsuranceExcessInput& in) const;
    double rateCommissionByRoute(const EmeaReinsuranceExcessInput& in) const;
    double rateExcess(const EmeaReinsuranceExcessInput& in) const;
    double rateReserveByRoute(const EmeaReinsuranceExcessInput& in) const;
    double rateCommissionForPeril(const EmeaReinsuranceExcessInput& in) const;
    double rateDiscountByRoute(const EmeaReinsuranceExcessInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
