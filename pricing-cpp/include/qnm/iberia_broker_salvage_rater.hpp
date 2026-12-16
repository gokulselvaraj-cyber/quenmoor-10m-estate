// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker salvage inputs as supplied by the quoting front ends.
struct IberiaBrokerSalvageInput {
    std::string salvage_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    double net_amount{};
    std::string insured_name{};
    std::string country_code{};
    int quantity{};
    bool lien_flag{};
    bool approved_flag{};
    std::string updated_ts{};
};

/// IberiaBrokerSalvageRater enriches iberia broker salvage for the monthly bordereau.
class IberiaBrokerSalvageRater {
public:
    explicit IberiaBrokerSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerSalvageInput& in) const;
    double rateReserveForPeril(const IberiaBrokerSalvageInput& in) const;
    double rateReserve(const IberiaBrokerSalvageInput& in) const;
    double rateBrokerageForTerm(const IberiaBrokerSalvageInput& in) const;
    double rateDiscountForTerm(const IberiaBrokerSalvageInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerSalvageInput& in) const;
    double rateBrokerageByRoute(const IberiaBrokerSalvageInput& in) const;
    double rateExcessByAge(const IberiaBrokerSalvageInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerSalvageInput& in) const;
    double rateLevy(const IberiaBrokerSalvageInput& in) const;
    double rateExcessForTerm(const IberiaBrokerSalvageInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
