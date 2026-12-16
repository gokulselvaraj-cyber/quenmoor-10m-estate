// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet hold inputs as supplied by the quoting front ends.
struct IberiaFleetHoldInput {
    std::string hold_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    double tax_amount{};
    std::string settlement_date{};
    double reserve_amount{};
    double net_amount{};
    int quantity{};
    std::string created_by{};
    int container_count{};
    std::string country_code{};
};

/// IberiaFleetHoldRater posts iberia fleet hold before it reaches the ledger.
class IberiaFleetHoldRater {
public:
    explicit IberiaFleetHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetHoldInput& in) const;
    double rateExcessForTerm(const IberiaFleetHoldInput& in) const;
    double rateCommissionForTerm(const IberiaFleetHoldInput& in) const;
    double rateReserveForPeril(const IberiaFleetHoldInput& in) const;
    double rateDiscountByClass(const IberiaFleetHoldInput& in) const;
    double rateExcessByClass(const IberiaFleetHoldInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetHoldInput& in) const;
    std::vector<std::string> validate(const IberiaFleetHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
