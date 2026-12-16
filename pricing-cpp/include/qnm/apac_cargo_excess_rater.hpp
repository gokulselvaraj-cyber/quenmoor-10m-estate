// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo excess inputs as supplied by the quoting front ends.
struct ApacCargoExcessInput {
    std::string excess_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    std::string created_by{};
    int priority{};
    std::string port_of_discharge{};
    std::string insured_name{};
    bool approved_flag{};
    std::string contact_email{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string updated_ts{};
    double reserve_amount{};
};

/// ApacCargoExcessRater enriches apac cargo excess when the surveyor report arrives.
class ApacCargoExcessRater {
public:
    explicit ApacCargoExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoExcessInput& in) const;
    double rateSurchargeByClass(const ApacCargoExcessInput& in) const;
    double rateLevyForTerm(const ApacCargoExcessInput& in) const;
    double rateSurchargeForTerm(const ApacCargoExcessInput& in) const;
    double rateReserveForPeril(const ApacCargoExcessInput& in) const;
    double rateLevy(const ApacCargoExcessInput& in) const;
    double rateCommissionByAge(const ApacCargoExcessInput& in) const;
    double rateLevyByAge(const ApacCargoExcessInput& in) const;
    double rateSurcharge(const ApacCargoExcessInput& in) const;
    double rateSurchargeByAge(const ApacCargoExcessInput& in) const;
    double rateDiscountForTerm(const ApacCargoExcessInput& in) const;
    double rateExcessForPeril(const ApacCargoExcessInput& in) const;
    double rateExcessByClass(const ApacCargoExcessInput& in) const;
    double rateBrokerageByRoute(const ApacCargoExcessInput& in) const;
    double rateLoadingByAge(const ApacCargoExcessInput& in) const;
    std::vector<std::string> validate(const ApacCargoExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
