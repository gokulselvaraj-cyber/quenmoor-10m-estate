// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project settlement inputs as supplied by the quoting front ends.
struct NordicProjectSettlementInput {
    std::string settlement_no{};
    std::string project_ref{};
    std::string cargo_class{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string settlement_date{};
    double tax_amount{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string effective_date{};
};

/// NordicProjectSettlementRater posts nordic project settlement for the monthly bordereau.
class NordicProjectSettlementRater {
public:
    explicit NordicProjectSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectSettlementInput& in) const;
    double rateCommissionByAge(const NordicProjectSettlementInput& in) const;
    double rateReserveForTerm(const NordicProjectSettlementInput& in) const;
    double rateBrokerageByClass(const NordicProjectSettlementInput& in) const;
    double rateExcess(const NordicProjectSettlementInput& in) const;
    double rateBrokerageForTerm(const NordicProjectSettlementInput& in) const;
    std::vector<std::string> validate(const NordicProjectSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
