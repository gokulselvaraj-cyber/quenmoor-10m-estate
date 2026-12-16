// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet settlement inputs as supplied by the quoting front ends.
struct IberiaFleetSettlementInput {
    std::string settlement_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string country_code{};
    double gross_amount{};
    std::string created_ts{};
    std::string expiry_date{};
};

/// IberiaFleetSettlementRater extracts iberia fleet settlement for sanction screening.
class IberiaFleetSettlementRater {
public:
    explicit IberiaFleetSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetSettlementInput& in) const;
    double rateBrokerageByAge(const IberiaFleetSettlementInput& in) const;
    double rateDiscountByClass(const IberiaFleetSettlementInput& in) const;
    double rateBrokerageByClass(const IberiaFleetSettlementInput& in) const;
    double rateLevyForTerm(const IberiaFleetSettlementInput& in) const;
    double rateSurchargeForPeril(const IberiaFleetSettlementInput& in) const;
    double rateReserveByClass(const IberiaFleetSettlementInput& in) const;
    double rateLevyByRoute(const IberiaFleetSettlementInput& in) const;
    double rateReserveForPeril(const IberiaFleetSettlementInput& in) const;
    double rateExcessByAge(const IberiaFleetSettlementInput& in) const;
    double rateCommission(const IberiaFleetSettlementInput& in) const;
    double rateCommissionForTerm(const IberiaFleetSettlementInput& in) const;
    double rateLoading(const IberiaFleetSettlementInput& in) const;
    double rateLoadingForTerm(const IberiaFleetSettlementInput& in) const;
    std::vector<std::string> validate(const IberiaFleetSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
