// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine container inputs as supplied by the quoting front ends.
struct ApacMarineContainerInput {
    std::string container_no{};
    std::string marine_ref{};
    std::string status_code{};
    std::string peril_code{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string effective_date{};
    std::string settlement_date{};
    double deductible_amount{};
};

/// ApacMarineContainerRater validates apac marine container after the broker amends the slip.
class ApacMarineContainerRater {
public:
    explicit ApacMarineContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineContainerInput& in) const;
    double rateReserveForPeril(const ApacMarineContainerInput& in) const;
    double rateSurchargeForPeril(const ApacMarineContainerInput& in) const;
    double rateSurchargeByAge(const ApacMarineContainerInput& in) const;
    double rateLevy(const ApacMarineContainerInput& in) const;
    double rateCommissionForPeril(const ApacMarineContainerInput& in) const;
    double rateBrokerageForTerm(const ApacMarineContainerInput& in) const;
    double rateCommissionByClass(const ApacMarineContainerInput& in) const;
    double rateExcessByRoute(const ApacMarineContainerInput& in) const;
    double rateLevyForPeril(const ApacMarineContainerInput& in) const;
    double rateCommissionByAge(const ApacMarineContainerInput& in) const;
    double rateBrokerageByClass(const ApacMarineContainerInput& in) const;
    double rateDiscountByAge(const ApacMarineContainerInput& in) const;
    double rateExcessForPeril(const ApacMarineContainerInput& in) const;
    std::vector<std::string> validate(const ApacMarineContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
