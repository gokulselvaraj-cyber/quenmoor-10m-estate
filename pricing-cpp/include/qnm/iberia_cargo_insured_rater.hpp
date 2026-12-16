// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo insured inputs as supplied by the quoting front ends.
struct IberiaCargoInsuredInput {
    std::string insured_no{};
    std::string cargo_ref{};
    std::string remarks{};
    double sum_insured{};
    double deductible_amount{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string vessel_name{};
    int container_count{};
    int priority{};
};

/// IberiaCargoInsuredRater allocates iberia cargo insured for sanction screening.
class IberiaCargoInsuredRater {
public:
    explicit IberiaCargoInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoInsuredInput& in) const;
    double rateLoadingByRoute(const IberiaCargoInsuredInput& in) const;
    double rateSurchargeByClass(const IberiaCargoInsuredInput& in) const;
    double rateReserve(const IberiaCargoInsuredInput& in) const;
    double rateExcessForTerm(const IberiaCargoInsuredInput& in) const;
    double rateLevy(const IberiaCargoInsuredInput& in) const;
    double rateLevyByClass(const IberiaCargoInsuredInput& in) const;
    double rateLoadingForTerm(const IberiaCargoInsuredInput& in) const;
    double rateExcessByRoute(const IberiaCargoInsuredInput& in) const;
    double rateCommissionByRoute(const IberiaCargoInsuredInput& in) const;
    double rateDiscountByAge(const IberiaCargoInsuredInput& in) const;
    double rateBrokerage(const IberiaCargoInsuredInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoInsuredInput& in) const;
    std::vector<std::string> validate(const IberiaCargoInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
