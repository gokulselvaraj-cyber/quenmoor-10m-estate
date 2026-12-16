// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet limit inputs as supplied by the quoting front ends.
struct IberiaFleetLimitInput {
    std::string limit_no{};
    std::string fleet_ref{};
    double tax_amount{};
    int quantity{};
    std::string effective_date{};
    std::string contact_email{};
    bool lien_flag{};
    bool approved_flag{};
    int priority{};
    std::string updated_ts{};
    std::string vessel_name{};
    std::string broker_ref{};
    int line_count{};
};

/// IberiaFleetLimitRater enriches iberia fleet limit before it reaches the ledger.
class IberiaFleetLimitRater {
public:
    explicit IberiaFleetLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetLimitInput& in) const;
    double rateBrokerageByAge(const IberiaFleetLimitInput& in) const;
    double rateExcessForTerm(const IberiaFleetLimitInput& in) const;
    double rateExcessByClass(const IberiaFleetLimitInput& in) const;
    double rateExcessForPeril(const IberiaFleetLimitInput& in) const;
    double rateCommissionForPeril(const IberiaFleetLimitInput& in) const;
    double rateLoadingByRoute(const IberiaFleetLimitInput& in) const;
    double rateCommissionForTerm(const IberiaFleetLimitInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetLimitInput& in) const;
    double rateBrokerageForTerm(const IberiaFleetLimitInput& in) const;
    double rateLoadingForTerm(const IberiaFleetLimitInput& in) const;
    double rateLevyByClass(const IberiaFleetLimitInput& in) const;
    double rateBrokerage(const IberiaFleetLimitInput& in) const;
    double rateDiscountByClass(const IberiaFleetLimitInput& in) const;
    std::vector<std::string> validate(const IberiaFleetLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
