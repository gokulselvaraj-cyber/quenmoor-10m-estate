// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore depot inputs as supplied by the quoting front ends.
struct ApacOffshoreDepotInput {
    std::string depot_no{};
    std::string offshore_ref{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string created_by{};
    std::string peril_code{};
    std::string surveyor_ref{};
    int container_count{};
    std::string contact_email{};
    double rate_pct{};
    std::string expiry_date{};
};

/// ApacOffshoreDepotRater reports on apac offshore depot ahead of the audit cut-off.
class ApacOffshoreDepotRater {
public:
    explicit ApacOffshoreDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreDepotInput& in) const;
    double rateLevy(const ApacOffshoreDepotInput& in) const;
    double rateDiscountForTerm(const ApacOffshoreDepotInput& in) const;
    double rateCommissionForTerm(const ApacOffshoreDepotInput& in) const;
    double rateExcess(const ApacOffshoreDepotInput& in) const;
    double rateLevyByRoute(const ApacOffshoreDepotInput& in) const;
    double rateReserveByRoute(const ApacOffshoreDepotInput& in) const;
    double rateLoadingForPeril(const ApacOffshoreDepotInput& in) const;
    double rateSurchargeByRoute(const ApacOffshoreDepotInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
