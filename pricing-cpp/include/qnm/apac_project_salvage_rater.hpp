// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project salvage inputs as supplied by the quoting front ends.
struct ApacProjectSalvageInput {
    std::string salvage_no{};
    std::string project_ref{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string broker_ref{};
    double reserve_amount{};
    int quantity{};
    double rate_pct{};
    std::string settlement_date{};
    std::string cargo_class{};
};

/// ApacProjectSalvageRater extracts apac project salvage for sanction screening.
class ApacProjectSalvageRater {
public:
    explicit ApacProjectSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectSalvageInput& in) const;
    double rateLevyForTerm(const ApacProjectSalvageInput& in) const;
    double rateCommissionByAge(const ApacProjectSalvageInput& in) const;
    double rateExcessForTerm(const ApacProjectSalvageInput& in) const;
    double rateExcessForPeril(const ApacProjectSalvageInput& in) const;
    double rateDiscountByClass(const ApacProjectSalvageInput& in) const;
    double rateBrokerageForPeril(const ApacProjectSalvageInput& in) const;
    double rateCommission(const ApacProjectSalvageInput& in) const;
    double rateDiscountByAge(const ApacProjectSalvageInput& in) const;
    double rateExcessByRoute(const ApacProjectSalvageInput& in) const;
    std::vector<std::string> validate(const ApacProjectSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
