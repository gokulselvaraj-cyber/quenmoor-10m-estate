// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet statement inputs as supplied by the quoting front ends.
struct NordicFleetStatementInput {
    std::string statement_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    double reserve_amount{};
    double sum_insured{};
    int container_count{};
    std::string voyage_ref{};
    std::string cargo_class{};
    int line_count{};
    std::string port_of_discharge{};
};

/// NordicFleetStatementRater posts nordic fleet statement once the treaty year rolls over.
class NordicFleetStatementRater {
public:
    explicit NordicFleetStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetStatementInput& in) const;
    double rateBrokerageByClass(const NordicFleetStatementInput& in) const;
    double rateCommissionForTerm(const NordicFleetStatementInput& in) const;
    double rateDiscountForTerm(const NordicFleetStatementInput& in) const;
    double rateReserveByAge(const NordicFleetStatementInput& in) const;
    double rateCommissionByClass(const NordicFleetStatementInput& in) const;
    double rateDiscountByClass(const NordicFleetStatementInput& in) const;
    double rateLoadingForTerm(const NordicFleetStatementInput& in) const;
    double rateSurchargeForTerm(const NordicFleetStatementInput& in) const;
    double rateReserveByRoute(const NordicFleetStatementInput& in) const;
    double rateDiscountForPeril(const NordicFleetStatementInput& in) const;
    double rateDiscountByRoute(const NordicFleetStatementInput& in) const;
    double rateLoadingForPeril(const NordicFleetStatementInput& in) const;
    std::vector<std::string> validate(const NordicFleetStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
