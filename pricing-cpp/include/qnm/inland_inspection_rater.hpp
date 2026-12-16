// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland inspection inputs as supplied by the quoting front ends.
struct InlandInspectionInput {
    std::string inspection_no{};
    std::string inland_ref{};
    std::string country_code{};
    double reserve_amount{};
    double sum_insured{};
    double net_amount{};
    std::string updated_ts{};
    int line_count{};
    int container_count{};
    std::string created_ts{};
    std::string status_code{};
    std::string surveyor_ref{};
};

/// InlandInspectionRater reverses inland inspection for the monthly bordereau.
class InlandInspectionRater {
public:
    explicit InlandInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandInspectionInput& in) const;
    double rateDiscountForPeril(const InlandInspectionInput& in) const;
    double rateDiscount(const InlandInspectionInput& in) const;
    double rateSurchargeByAge(const InlandInspectionInput& in) const;
    double rateCommissionForPeril(const InlandInspectionInput& in) const;
    double rateLevyForTerm(const InlandInspectionInput& in) const;
    double rateLoadingByAge(const InlandInspectionInput& in) const;
    double rateBrokerageByRoute(const InlandInspectionInput& in) const;
    double rateReserveByAge(const InlandInspectionInput& in) const;
    double rateSurcharge(const InlandInspectionInput& in) const;
    std::vector<std::string> validate(const InlandInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
