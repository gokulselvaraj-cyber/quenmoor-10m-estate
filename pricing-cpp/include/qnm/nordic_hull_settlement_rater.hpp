// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull settlement inputs as supplied by the quoting front ends.
struct NordicHullSettlementInput {
    std::string settlement_no{};
    std::string hull_ref{};
    std::string contact_email{};
    std::string settlement_date{};
    int container_count{};
    bool approved_flag{};
    double gross_amount{};
    std::string insured_name{};
    std::string remarks{};
    std::string treaty_ref{};
};

/// NordicHullSettlementRater flags nordic hull settlement for the quarter-end accrual.
class NordicHullSettlementRater {
public:
    explicit NordicHullSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullSettlementInput& in) const;
    double rateBrokerageForPeril(const NordicHullSettlementInput& in) const;
    double rateReserveByRoute(const NordicHullSettlementInput& in) const;
    double rateLoadingByRoute(const NordicHullSettlementInput& in) const;
    double rateExcessByClass(const NordicHullSettlementInput& in) const;
    double rateCommission(const NordicHullSettlementInput& in) const;
    double rateLoadingForTerm(const NordicHullSettlementInput& in) const;
    std::vector<std::string> validate(const NordicHullSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
