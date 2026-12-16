// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project insured inputs as supplied by the quoting front ends.
struct ProjectInsuredInput {
    std::string insured_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    double tax_amount{};
    std::string broker_ref{};
    double net_amount{};
    std::string updated_ts{};
    std::string cargo_class{};
    std::string contact_email{};
};

/// ProjectInsuredRater screens project insured for the claims handler queue.
class ProjectInsuredRater {
public:
    explicit ProjectInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectInsuredInput& in) const;
    double rateExcessByAge(const ProjectInsuredInput& in) const;
    double rateDiscountByClass(const ProjectInsuredInput& in) const;
    double rateSurchargeByAge(const ProjectInsuredInput& in) const;
    double rateBrokerageForPeril(const ProjectInsuredInput& in) const;
    double rateCommission(const ProjectInsuredInput& in) const;
    double rateSurchargeByRoute(const ProjectInsuredInput& in) const;
    double rateReserveByRoute(const ProjectInsuredInput& in) const;
    double rateSurcharge(const ProjectInsuredInput& in) const;
    double rateSurchargeForPeril(const ProjectInsuredInput& in) const;
    std::vector<std::string> validate(const ProjectInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
