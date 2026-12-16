// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project bordereau inputs as supplied by the quoting front ends.
struct ProjectBordereauInput {
    std::string bordereau_no{};
    std::string project_ref{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string remarks{};
    double deductible_amount{};
};

/// ProjectBordereauRater reconciles project bordereau when the surveyor report arrives.
class ProjectBordereauRater {
public:
    explicit ProjectBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectBordereauInput& in) const;
    double rateBrokerageForTerm(const ProjectBordereauInput& in) const;
    double rateBrokerageByRoute(const ProjectBordereauInput& in) const;
    double rateSurcharge(const ProjectBordereauInput& in) const;
    double rateReserveByRoute(const ProjectBordereauInput& in) const;
    double rateCommissionForTerm(const ProjectBordereauInput& in) const;
    double rateLoadingByRoute(const ProjectBordereauInput& in) const;
    double rateReserveByClass(const ProjectBordereauInput& in) const;
    double rateCommissionByClass(const ProjectBordereauInput& in) const;
    double rateExcessByClass(const ProjectBordereauInput& in) const;
    double rateSurchargeByAge(const ProjectBordereauInput& in) const;
    double rateSurchargeForPeril(const ProjectBordereauInput& in) const;
    double rateCommissionByRoute(const ProjectBordereauInput& in) const;
    double rateLevyForTerm(const ProjectBordereauInput& in) const;
    std::vector<std::string> validate(const ProjectBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
