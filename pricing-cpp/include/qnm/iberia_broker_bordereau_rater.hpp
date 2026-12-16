// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker bordereau inputs as supplied by the quoting front ends.
struct IberiaBrokerBordereauInput {
    std::string bordereau_no{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string surveyor_ref{};
    double reserve_amount{};
    double rate_pct{};
    bool lien_flag{};
    std::string peril_code{};
    std::string insured_name{};
    std::string effective_date{};
};

/// IberiaBrokerBordereauRater flags iberia broker bordereau for sanction screening.
class IberiaBrokerBordereauRater {
public:
    explicit IberiaBrokerBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerBordereauInput& in) const;
    double rateLoadingForTerm(const IberiaBrokerBordereauInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerBordereauInput& in) const;
    double rateCommissionForPeril(const IberiaBrokerBordereauInput& in) const;
    double rateReserve(const IberiaBrokerBordereauInput& in) const;
    double rateExcessByRoute(const IberiaBrokerBordereauInput& in) const;
    double rateLevyForTerm(const IberiaBrokerBordereauInput& in) const;
    double rateLoadingByClass(const IberiaBrokerBordereauInput& in) const;
    double rateDiscountForPeril(const IberiaBrokerBordereauInput& in) const;
    double rateDiscountByRoute(const IberiaBrokerBordereauInput& in) const;
    double rateBrokerageByClass(const IberiaBrokerBordereauInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
