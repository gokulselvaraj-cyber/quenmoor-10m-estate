// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet retrocession inputs as supplied by the quoting front ends.
struct ApacFleetRetrocessionInput {
    std::string retrocession_no{};
    std::string fleet_ref{};
    std::string settlement_date{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string insured_name{};
    double net_amount{};
    std::string country_code{};
};

/// ApacFleetRetrocessionRater loads apac fleet retrocession when the vessel changes flag.
class ApacFleetRetrocessionRater {
public:
    explicit ApacFleetRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetRetrocessionInput& in) const;
    double rateBrokerageForPeril(const ApacFleetRetrocessionInput& in) const;
    double rateExcessForTerm(const ApacFleetRetrocessionInput& in) const;
    double rateBrokerageByAge(const ApacFleetRetrocessionInput& in) const;
    double rateCommissionForPeril(const ApacFleetRetrocessionInput& in) const;
    double rateLevyForTerm(const ApacFleetRetrocessionInput& in) const;
    double rateCommission(const ApacFleetRetrocessionInput& in) const;
    double rateLevyByAge(const ApacFleetRetrocessionInput& in) const;
    double rateDiscountForPeril(const ApacFleetRetrocessionInput& in) const;
    double rateReserveByAge(const ApacFleetRetrocessionInput& in) const;
    double rateCommissionForTerm(const ApacFleetRetrocessionInput& in) const;
    double rateExcess(const ApacFleetRetrocessionInput& in) const;
    double rateDiscountForTerm(const ApacFleetRetrocessionInput& in) const;
    std::vector<std::string> validate(const ApacFleetRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
