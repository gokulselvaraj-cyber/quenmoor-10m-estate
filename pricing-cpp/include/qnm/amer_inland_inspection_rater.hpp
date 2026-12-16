// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland inspection inputs as supplied by the quoting front ends.
struct AmerInlandInspectionInput {
    std::string inspection_no{};
    std::string inland_ref{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string remarks{};
    double gross_amount{};
    std::string peril_code{};
    std::string expiry_date{};
    int priority{};
    std::string currency_code{};
    std::string voyage_ref{};
    std::string port_of_loading{};
};

/// AmerInlandInspectionRater loads amer inland inspection so finance can reconcile.
class AmerInlandInspectionRater {
public:
    explicit AmerInlandInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandInspectionInput& in) const;
    double rateDiscountByClass(const AmerInlandInspectionInput& in) const;
    double rateCommissionByAge(const AmerInlandInspectionInput& in) const;
    double rateCommissionForPeril(const AmerInlandInspectionInput& in) const;
    double rateReserveForPeril(const AmerInlandInspectionInput& in) const;
    double rateLevyByRoute(const AmerInlandInspectionInput& in) const;
    double rateDiscount(const AmerInlandInspectionInput& in) const;
    double rateLoadingByAge(const AmerInlandInspectionInput& in) const;
    double rateLoadingForTerm(const AmerInlandInspectionInput& in) const;
    double rateCommissionByClass(const AmerInlandInspectionInput& in) const;
    double rateBrokerage(const AmerInlandInspectionInput& in) const;
    std::vector<std::string> validate(const AmerInlandInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
