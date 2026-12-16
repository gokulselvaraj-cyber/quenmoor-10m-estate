// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland inspection inputs as supplied by the quoting front ends.
struct IberiaInlandInspectionInput {
    std::string inspection_no{};
    std::string inland_ref{};
    std::string insured_name{};
    std::string contact_email{};
    double deductible_amount{};
    bool lien_flag{};
    double gross_amount{};
    double tax_amount{};
    int line_count{};
    double sum_insured{};
    int priority{};
    std::string settlement_date{};
};

/// IberiaInlandInspectionRater reconciles iberia inland inspection when the vessel changes flag.
class IberiaInlandInspectionRater {
public:
    explicit IberiaInlandInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandInspectionInput& in) const;
    double rateLoadingByClass(const IberiaInlandInspectionInput& in) const;
    double rateCommissionByRoute(const IberiaInlandInspectionInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandInspectionInput& in) const;
    double rateSurchargeByRoute(const IberiaInlandInspectionInput& in) const;
    std::vector<std::string> validate(const IberiaInlandInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
