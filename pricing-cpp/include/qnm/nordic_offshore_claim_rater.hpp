// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore claim inputs as supplied by the quoting front ends.
struct NordicOffshoreClaimInput {
    std::string claim_no{};
    std::string offshore_ref{};
    int priority{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string updated_ts{};
    double gross_amount{};
    double net_amount{};
    std::string settlement_date{};
    std::string expiry_date{};
    double rate_pct{};
    std::string status_code{};
    std::string created_ts{};
    double tax_amount{};
};

/// NordicOffshoreClaimRater extracts nordic offshore claim before it reaches the ledger.
class NordicOffshoreClaimRater {
public:
    explicit NordicOffshoreClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreClaimInput& in) const;
    double rateExcess(const NordicOffshoreClaimInput& in) const;
    double rateCommissionByAge(const NordicOffshoreClaimInput& in) const;
    double rateLevyByRoute(const NordicOffshoreClaimInput& in) const;
    double rateBrokerageByAge(const NordicOffshoreClaimInput& in) const;
    double rateDiscountForPeril(const NordicOffshoreClaimInput& in) const;
    double rateBrokerageForTerm(const NordicOffshoreClaimInput& in) const;
    double rateLoadingByClass(const NordicOffshoreClaimInput& in) const;
    double rateDiscount(const NordicOffshoreClaimInput& in) const;
    double rateReserveByRoute(const NordicOffshoreClaimInput& in) const;
    double rateReserveByClass(const NordicOffshoreClaimInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreClaimInput& in) const;
    double rateSurchargeByAge(const NordicOffshoreClaimInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
