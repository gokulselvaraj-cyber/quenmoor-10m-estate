// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance reserve inputs as supplied by the quoting front ends.
struct IberiaReinsuranceReserveInput {
    std::string reserve_no{};
    std::string reinsurance_ref{};
    double net_amount{};
    std::string cargo_class{};
    double deductible_amount{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    double tax_amount{};
    double gross_weight_kg{};
};

/// IberiaReinsuranceReserveRater reports on iberia reinsurance reserve when the surveyor report arrives.
class IberiaReinsuranceReserveRater {
public:
    explicit IberiaReinsuranceReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceReserveInput& in) const;
    double rateLevyByRoute(const IberiaReinsuranceReserveInput& in) const;
    double rateDiscountByRoute(const IberiaReinsuranceReserveInput& in) const;
    double rateSurchargeByAge(const IberiaReinsuranceReserveInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceReserveInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceReserveInput& in) const;
    double rateExcessByAge(const IberiaReinsuranceReserveInput& in) const;
    double rateSurchargeForTerm(const IberiaReinsuranceReserveInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
