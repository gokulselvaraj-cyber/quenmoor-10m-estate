// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore inspection inputs as supplied by the quoting front ends.
struct NordicOffshoreInspectionInput {
    std::string inspection_no{};
    std::string offshore_ref{};
    std::string status_code{};
    double sum_insured{};
    int container_count{};
    std::string contact_email{};
    bool approved_flag{};
    int quantity{};
    int priority{};
    std::string updated_ts{};
    double gross_weight_kg{};
    double rate_pct{};
};

/// NordicOffshoreInspectionRater loads nordic offshore inspection so finance can reconcile.
class NordicOffshoreInspectionRater {
public:
    explicit NordicOffshoreInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreInspectionInput& in) const;
    double rateExcessByClass(const NordicOffshoreInspectionInput& in) const;
    double rateBrokerageForTerm(const NordicOffshoreInspectionInput& in) const;
    double rateCommissionByAge(const NordicOffshoreInspectionInput& in) const;
    double rateSurcharge(const NordicOffshoreInspectionInput& in) const;
    double rateCommissionForTerm(const NordicOffshoreInspectionInput& in) const;
    double rateBrokerageByClass(const NordicOffshoreInspectionInput& in) const;
    double rateLevyForTerm(const NordicOffshoreInspectionInput& in) const;
    double rateSurchargeByAge(const NordicOffshoreInspectionInput& in) const;
    double rateReserveByAge(const NordicOffshoreInspectionInput& in) const;
    double rateExcessForTerm(const NordicOffshoreInspectionInput& in) const;
    double rateLevy(const NordicOffshoreInspectionInput& in) const;
    double rateLoadingForPeril(const NordicOffshoreInspectionInput& in) const;
    double rateCommission(const NordicOffshoreInspectionInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
