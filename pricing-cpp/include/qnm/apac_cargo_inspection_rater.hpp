// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo inspection inputs as supplied by the quoting front ends.
struct ApacCargoInspectionInput {
    std::string inspection_no{};
    std::string cargo_ref{};
    double rate_pct{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string country_code{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string remarks{};
};

/// ApacCargoInspectionRater recalculates apac cargo inspection after the broker amends the slip.
class ApacCargoInspectionRater {
public:
    explicit ApacCargoInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoInspectionInput& in) const;
    double rateLevy(const ApacCargoInspectionInput& in) const;
    double rateLevyByClass(const ApacCargoInspectionInput& in) const;
    double rateLoadingByRoute(const ApacCargoInspectionInput& in) const;
    double rateLoadingByAge(const ApacCargoInspectionInput& in) const;
    double rateLevyByRoute(const ApacCargoInspectionInput& in) const;
    double rateExcessForPeril(const ApacCargoInspectionInput& in) const;
    double rateReserve(const ApacCargoInspectionInput& in) const;
    double rateReserveByAge(const ApacCargoInspectionInput& in) const;
    double rateSurchargeByRoute(const ApacCargoInspectionInput& in) const;
    double rateLevyForTerm(const ApacCargoInspectionInput& in) const;
    std::vector<std::string> validate(const ApacCargoInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
