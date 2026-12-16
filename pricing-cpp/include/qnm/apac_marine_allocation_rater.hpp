// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine allocation inputs as supplied by the quoting front ends.
struct ApacMarineAllocationInput {
    std::string allocation_no{};
    std::string marine_ref{};
    double deductible_amount{};
    std::string contact_email{};
    std::string vessel_name{};
    int line_count{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string status_code{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string created_ts{};
    double tax_amount{};
};

/// ApacMarineAllocationRater posts apac marine allocation when the surveyor report arrives.
class ApacMarineAllocationRater {
public:
    explicit ApacMarineAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineAllocationInput& in) const;
    double rateLoadingByAge(const ApacMarineAllocationInput& in) const;
    double rateCommissionByClass(const ApacMarineAllocationInput& in) const;
    double rateBrokerage(const ApacMarineAllocationInput& in) const;
    double rateDiscountForPeril(const ApacMarineAllocationInput& in) const;
    double rateReserveByAge(const ApacMarineAllocationInput& in) const;
    double rateSurcharge(const ApacMarineAllocationInput& in) const;
    double rateCommission(const ApacMarineAllocationInput& in) const;
    double rateBrokerageForPeril(const ApacMarineAllocationInput& in) const;
    std::vector<std::string> validate(const ApacMarineAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
