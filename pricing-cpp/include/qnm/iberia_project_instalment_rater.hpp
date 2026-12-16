// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project instalment inputs as supplied by the quoting front ends.
struct IberiaProjectInstalmentInput {
    std::string instalment_no{};
    std::string project_ref{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string contact_email{};
    double sum_insured{};
    std::string surveyor_ref{};
    int line_count{};
    bool approved_flag{};
};

/// IberiaProjectInstalmentRater approves iberia project instalment for the quarter-end accrual.
class IberiaProjectInstalmentRater {
public:
    explicit IberiaProjectInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectInstalmentInput& in) const;
    double rateLoadingByRoute(const IberiaProjectInstalmentInput& in) const;
    double rateCommissionByClass(const IberiaProjectInstalmentInput& in) const;
    double rateSurchargeByAge(const IberiaProjectInstalmentInput& in) const;
    double rateBrokerageForPeril(const IberiaProjectInstalmentInput& in) const;
    double rateReserveByRoute(const IberiaProjectInstalmentInput& in) const;
    double rateSurchargeByClass(const IberiaProjectInstalmentInput& in) const;
    double rateBrokerageByClass(const IberiaProjectInstalmentInput& in) const;
    double rateBrokerageByRoute(const IberiaProjectInstalmentInput& in) const;
    double rateExcessForPeril(const IberiaProjectInstalmentInput& in) const;
    double rateBrokerageForTerm(const IberiaProjectInstalmentInput& in) const;
    double rateReserveByAge(const IberiaProjectInstalmentInput& in) const;
    double rateDiscount(const IberiaProjectInstalmentInput& in) const;
    std::vector<std::string> validate(const IberiaProjectInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
