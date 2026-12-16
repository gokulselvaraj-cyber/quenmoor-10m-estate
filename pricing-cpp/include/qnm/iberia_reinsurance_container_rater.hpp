// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance container inputs as supplied by the quoting front ends.
struct IberiaReinsuranceContainerInput {
    std::string container_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    double sum_insured{};
    std::string effective_date{};
    int line_count{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string created_by{};
};

/// IberiaReinsuranceContainerRater enriches iberia reinsurance container ahead of the audit cut-off.
class IberiaReinsuranceContainerRater {
public:
    explicit IberiaReinsuranceContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceContainerInput& in) const;
    double rateSurchargeByClass(const IberiaReinsuranceContainerInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceContainerInput& in) const;
    double rateReserveByAge(const IberiaReinsuranceContainerInput& in) const;
    double rateSurchargeByRoute(const IberiaReinsuranceContainerInput& in) const;
    double rateDiscountForTerm(const IberiaReinsuranceContainerInput& in) const;
    double rateExcessForTerm(const IberiaReinsuranceContainerInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceContainerInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceContainerInput& in) const;
    double rateCommissionForPeril(const IberiaReinsuranceContainerInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
