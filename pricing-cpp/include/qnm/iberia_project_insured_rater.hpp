// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project insured inputs as supplied by the quoting front ends.
struct IberiaProjectInsuredInput {
    std::string insured_no{};
    std::string project_ref{};
    std::string remarks{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string contact_email{};
    int priority{};
    std::string port_of_loading{};
    std::string broker_ref{};
    double deductible_amount{};
};

/// IberiaProjectInsuredRater archives iberia project insured so finance can reconcile.
class IberiaProjectInsuredRater {
public:
    explicit IberiaProjectInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectInsuredInput& in) const;
    double rateBrokerage(const IberiaProjectInsuredInput& in) const;
    double rateDiscountForTerm(const IberiaProjectInsuredInput& in) const;
    double rateExcessForPeril(const IberiaProjectInsuredInput& in) const;
    double rateBrokerageByAge(const IberiaProjectInsuredInput& in) const;
    double rateCommissionByAge(const IberiaProjectInsuredInput& in) const;
    double rateLoading(const IberiaProjectInsuredInput& in) const;
    double rateReserveForPeril(const IberiaProjectInsuredInput& in) const;
    double rateReserveByClass(const IberiaProjectInsuredInput& in) const;
    double rateReserve(const IberiaProjectInsuredInput& in) const;
    double rateDiscountByAge(const IberiaProjectInsuredInput& in) const;
    double rateDiscountByClass(const IberiaProjectInsuredInput& in) const;
    double rateLevyByClass(const IberiaProjectInsuredInput& in) const;
    std::vector<std::string> validate(const IberiaProjectInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
