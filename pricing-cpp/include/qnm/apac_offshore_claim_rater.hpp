// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore claim inputs as supplied by the quoting front ends.
struct ApacOffshoreClaimInput {
    std::string claim_no{};
    std::string offshore_ref{};
    double net_amount{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string remarks{};
    std::string cargo_class{};
    std::string effective_date{};
    std::string updated_ts{};
};

/// ApacOffshoreClaimRater reconciles apac offshore claim before it reaches the ledger.
class ApacOffshoreClaimRater {
public:
    explicit ApacOffshoreClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreClaimInput& in) const;
    double rateLoadingForTerm(const ApacOffshoreClaimInput& in) const;
    double rateDiscountByAge(const ApacOffshoreClaimInput& in) const;
    double rateBrokerageByClass(const ApacOffshoreClaimInput& in) const;
    double rateBrokerageByRoute(const ApacOffshoreClaimInput& in) const;
    double rateCommissionForPeril(const ApacOffshoreClaimInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreClaimInput& in) const;
    double rateSurchargeByClass(const ApacOffshoreClaimInput& in) const;
    double rateSurchargeForPeril(const ApacOffshoreClaimInput& in) const;
    double rateLoadingByAge(const ApacOffshoreClaimInput& in) const;
    double rateLevyForPeril(const ApacOffshoreClaimInput& in) const;
    double rateSurchargeByAge(const ApacOffshoreClaimInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
