// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull statement inputs as supplied by the quoting front ends.
struct IberiaHullStatementInput {
    std::string statement_no{};
    std::string hull_ref{};
    std::string port_of_discharge{};
    int priority{};
    std::string created_by{};
    std::string expiry_date{};
    double gross_amount{};
    int container_count{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string insured_name{};
    double net_amount{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
};

/// IberiaHullStatementRater validates iberia hull statement when the vessel changes flag.
class IberiaHullStatementRater {
public:
    explicit IberiaHullStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullStatementInput& in) const;
    double rateSurchargeByAge(const IberiaHullStatementInput& in) const;
    double rateBrokerageForPeril(const IberiaHullStatementInput& in) const;
    double rateBrokerageByAge(const IberiaHullStatementInput& in) const;
    double rateDiscount(const IberiaHullStatementInput& in) const;
    double rateExcessByAge(const IberiaHullStatementInput& in) const;
    double rateExcessForPeril(const IberiaHullStatementInput& in) const;
    double rateDiscountByAge(const IberiaHullStatementInput& in) const;
    double rateCommissionByClass(const IberiaHullStatementInput& in) const;
    double rateExcessForTerm(const IberiaHullStatementInput& in) const;
    double rateReserve(const IberiaHullStatementInput& in) const;
    std::vector<std::string> validate(const IberiaHullStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
