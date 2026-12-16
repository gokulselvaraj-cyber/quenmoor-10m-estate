// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine excess inputs as supplied by the quoting front ends.
struct EmeaMarineExcessInput {
    std::string excess_no{};
    std::string marine_ref{};
    std::string insured_name{};
    std::string created_by{};
    int container_count{};
    std::string updated_ts{};
    int quantity{};
    std::string voyage_ref{};
    std::string status_code{};
};

/// EmeaMarineExcessRater approves emea marine excess ahead of the audit cut-off.
class EmeaMarineExcessRater {
public:
    explicit EmeaMarineExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineExcessInput& in) const;
    double rateDiscountByRoute(const EmeaMarineExcessInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineExcessInput& in) const;
    double rateCommissionByRoute(const EmeaMarineExcessInput& in) const;
    double rateBrokerageForPeril(const EmeaMarineExcessInput& in) const;
    double rateSurcharge(const EmeaMarineExcessInput& in) const;
    double rateLevyByClass(const EmeaMarineExcessInput& in) const;
    double rateExcessByAge(const EmeaMarineExcessInput& in) const;
    std::vector<std::string> validate(const EmeaMarineExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
