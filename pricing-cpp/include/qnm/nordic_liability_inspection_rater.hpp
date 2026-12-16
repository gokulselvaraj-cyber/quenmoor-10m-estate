// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability inspection inputs as supplied by the quoting front ends.
struct NordicLiabilityInspectionInput {
    std::string inspection_no{};
    std::string liability_ref{};
    int priority{};
    double net_amount{};
    double gross_amount{};
    std::string remarks{};
    std::string settlement_date{};
    std::string cargo_class{};
    std::string status_code{};
    bool cancelled_flag{};
};

/// NordicLiabilityInspectionRater screens nordic liability inspection for sanction screening.
class NordicLiabilityInspectionRater {
public:
    explicit NordicLiabilityInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityInspectionInput& in) const;
    double rateDiscountByClass(const NordicLiabilityInspectionInput& in) const;
    double rateLoadingByClass(const NordicLiabilityInspectionInput& in) const;
    double rateReserve(const NordicLiabilityInspectionInput& in) const;
    double rateExcessForPeril(const NordicLiabilityInspectionInput& in) const;
    double rateBrokerageByRoute(const NordicLiabilityInspectionInput& in) const;
    double rateLoadingForTerm(const NordicLiabilityInspectionInput& in) const;
    double rateSurchargeByAge(const NordicLiabilityInspectionInput& in) const;
    double rateReserveForTerm(const NordicLiabilityInspectionInput& in) const;
    double rateCommissionByClass(const NordicLiabilityInspectionInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
