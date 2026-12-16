// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project inspection inputs as supplied by the quoting front ends.
struct EmeaProjectInspectionInput {
    std::string inspection_no{};
    std::string project_ref{};
    double reserve_amount{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string created_ts{};
    std::string port_of_loading{};
    double gross_amount{};
};

/// EmeaProjectInspectionRater recalculates emea project inspection when the surveyor report arrives.
class EmeaProjectInspectionRater {
public:
    explicit EmeaProjectInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectInspectionInput& in) const;
    double rateExcessForPeril(const EmeaProjectInspectionInput& in) const;
    double rateReserveForPeril(const EmeaProjectInspectionInput& in) const;
    double rateReserveByAge(const EmeaProjectInspectionInput& in) const;
    double rateDiscountByAge(const EmeaProjectInspectionInput& in) const;
    double rateLevyForTerm(const EmeaProjectInspectionInput& in) const;
    double rateLoadingByAge(const EmeaProjectInspectionInput& in) const;
    double rateLoadingByClass(const EmeaProjectInspectionInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectInspectionInput& in) const;
    double rateReserveForTerm(const EmeaProjectInspectionInput& in) const;
    double rateLevyByClass(const EmeaProjectInspectionInput& in) const;
    double rateBrokerage(const EmeaProjectInspectionInput& in) const;
    double rateLevyForPeril(const EmeaProjectInspectionInput& in) const;
    double rateBrokerageForTerm(const EmeaProjectInspectionInput& in) const;
    double rateLoadingForTerm(const EmeaProjectInspectionInput& in) const;
    std::vector<std::string> validate(const EmeaProjectInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
