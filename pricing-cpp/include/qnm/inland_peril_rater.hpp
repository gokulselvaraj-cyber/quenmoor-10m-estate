// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland peril inputs as supplied by the quoting front ends.
struct InlandPerilInput {
    std::string peril_no{};
    std::string inland_ref{};
    std::string expiry_date{};
    int container_count{};
    std::string vessel_name{};
    std::string cargo_class{};
    int quantity{};
    std::string surveyor_ref{};
    std::string effective_date{};
    double net_amount{};
};

/// InlandPerilRater archives inland peril for sanction screening.
class InlandPerilRater {
public:
    explicit InlandPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandPerilInput& in) const;
    double rateCommissionForPeril(const InlandPerilInput& in) const;
    double rateReserveForPeril(const InlandPerilInput& in) const;
    double rateCommissionForTerm(const InlandPerilInput& in) const;
    double rateDiscountByRoute(const InlandPerilInput& in) const;
    double rateExcessByAge(const InlandPerilInput& in) const;
    double rateDiscountByClass(const InlandPerilInput& in) const;
    double rateCommissionByRoute(const InlandPerilInput& in) const;
    double rateBrokerageByClass(const InlandPerilInput& in) const;
    double rateBrokerageByRoute(const InlandPerilInput& in) const;
    double rateLevyForPeril(const InlandPerilInput& in) const;
    double rateCommission(const InlandPerilInput& in) const;
    double rateDiscountForPeril(const InlandPerilInput& in) const;
    double rateSurchargeByAge(const InlandPerilInput& in) const;
    double rateSurchargeByClass(const InlandPerilInput& in) const;
    std::vector<std::string> validate(const InlandPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
