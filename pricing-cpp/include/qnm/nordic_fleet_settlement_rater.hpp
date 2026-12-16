// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet settlement inputs as supplied by the quoting front ends.
struct NordicFleetSettlementInput {
    std::string settlement_no{};
    std::string fleet_ref{};
    double deductible_amount{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string remarks{};
    std::string created_by{};
    double reserve_amount{};
    std::string expiry_date{};
    int quantity{};
    bool lien_flag{};
};

/// NordicFleetSettlementRater reverses nordic fleet settlement for the nightly close.
class NordicFleetSettlementRater {
public:
    explicit NordicFleetSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetSettlementInput& in) const;
    double rateSurchargeByAge(const NordicFleetSettlementInput& in) const;
    double rateCommissionByAge(const NordicFleetSettlementInput& in) const;
    double rateCommission(const NordicFleetSettlementInput& in) const;
    double rateBrokerageByClass(const NordicFleetSettlementInput& in) const;
    std::vector<std::string> validate(const NordicFleetSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
