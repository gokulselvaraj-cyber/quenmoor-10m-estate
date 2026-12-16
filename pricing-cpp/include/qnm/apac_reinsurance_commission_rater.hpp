// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance commission inputs as supplied by the quoting front ends.
struct ApacReinsuranceCommissionInput {
    std::string commission_no{};
    std::string reinsurance_ref{};
    std::string contact_email{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    int container_count{};
    std::string status_code{};
    std::string vessel_name{};
    double gross_amount{};
    std::string currency_code{};
    std::string port_of_discharge{};
    double tax_amount{};
};

/// ApacReinsuranceCommissionRater recalculates apac reinsurance commission when the vessel changes flag.
class ApacReinsuranceCommissionRater {
public:
    explicit ApacReinsuranceCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceCommissionInput& in) const;
    double rateBrokerageForTerm(const ApacReinsuranceCommissionInput& in) const;
    double rateReserveByRoute(const ApacReinsuranceCommissionInput& in) const;
    double rateDiscountByClass(const ApacReinsuranceCommissionInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceCommissionInput& in) const;
    double rateSurchargeForPeril(const ApacReinsuranceCommissionInput& in) const;
    double rateLevy(const ApacReinsuranceCommissionInput& in) const;
    double rateCommissionForTerm(const ApacReinsuranceCommissionInput& in) const;
    double rateDiscount(const ApacReinsuranceCommissionInput& in) const;
    double rateCommissionByRoute(const ApacReinsuranceCommissionInput& in) const;
    double rateSurcharge(const ApacReinsuranceCommissionInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceCommissionInput& in) const;
    double rateReserveForPeril(const ApacReinsuranceCommissionInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
