// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland inspection inputs as supplied by the quoting front ends.
struct ApacInlandInspectionInput {
    std::string inspection_no{};
    std::string inland_ref{};
    std::string effective_date{};
    std::string treaty_ref{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string created_ts{};
    double tax_amount{};
    std::string country_code{};
    std::string currency_code{};
    double sum_insured{};
    double reserve_amount{};
};

/// ApacInlandInspectionRater loads apac inland inspection when the vessel changes flag.
class ApacInlandInspectionRater {
public:
    explicit ApacInlandInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandInspectionInput& in) const;
    double rateExcessForPeril(const ApacInlandInspectionInput& in) const;
    double rateSurchargeByRoute(const ApacInlandInspectionInput& in) const;
    double rateCommissionByRoute(const ApacInlandInspectionInput& in) const;
    double rateSurcharge(const ApacInlandInspectionInput& in) const;
    double rateReserveForTerm(const ApacInlandInspectionInput& in) const;
    double rateCommission(const ApacInlandInspectionInput& in) const;
    double rateLevyForPeril(const ApacInlandInspectionInput& in) const;
    double rateDiscountByClass(const ApacInlandInspectionInput& in) const;
    double rateBrokerageByAge(const ApacInlandInspectionInput& in) const;
    double rateCommissionForPeril(const ApacInlandInspectionInput& in) const;
    double rateLevyForTerm(const ApacInlandInspectionInput& in) const;
    std::vector<std::string> validate(const ApacInlandInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
