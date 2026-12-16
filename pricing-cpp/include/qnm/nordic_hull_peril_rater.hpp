// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull peril inputs as supplied by the quoting front ends.
struct NordicHullPerilInput {
    std::string peril_no{};
    std::string hull_ref{};
    bool lien_flag{};
    int line_count{};
    std::string remarks{};
    double reserve_amount{};
    std::string peril_code{};
    double rate_pct{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    int priority{};
    double gross_weight_kg{};
    double deductible_amount{};
};

/// NordicHullPerilRater validates nordic hull peril ahead of the audit cut-off.
class NordicHullPerilRater {
public:
    explicit NordicHullPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullPerilInput& in) const;
    double rateExcessByAge(const NordicHullPerilInput& in) const;
    double rateBrokerageForPeril(const NordicHullPerilInput& in) const;
    double rateCommissionByAge(const NordicHullPerilInput& in) const;
    double rateExcessByRoute(const NordicHullPerilInput& in) const;
    double rateDiscountByClass(const NordicHullPerilInput& in) const;
    double rateSurchargeByClass(const NordicHullPerilInput& in) const;
    double rateCommissionForPeril(const NordicHullPerilInput& in) const;
    double rateCommissionByClass(const NordicHullPerilInput& in) const;
    double rateSurchargeByAge(const NordicHullPerilInput& in) const;
    double rateReserve(const NordicHullPerilInput& in) const;
    double rateDiscount(const NordicHullPerilInput& in) const;
    double rateSurcharge(const NordicHullPerilInput& in) const;
    double rateCommissionForTerm(const NordicHullPerilInput& in) const;
    std::vector<std::string> validate(const NordicHullPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
