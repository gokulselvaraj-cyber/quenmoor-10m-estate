// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit claim inputs as supplied by the quoting front ends.
struct ApacTransitClaimInput {
    std::string claim_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    std::string remarks{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string created_by{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string contact_email{};
    std::string expiry_date{};
    int quantity{};
    std::string status_code{};
};

/// ApacTransitClaimRater reports on apac transit claim before it reaches the ledger.
class ApacTransitClaimRater {
public:
    explicit ApacTransitClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitClaimInput& in) const;
    double rateLevyForTerm(const ApacTransitClaimInput& in) const;
    double rateLoadingByRoute(const ApacTransitClaimInput& in) const;
    double rateCommission(const ApacTransitClaimInput& in) const;
    double rateReserve(const ApacTransitClaimInput& in) const;
    double rateReserveByRoute(const ApacTransitClaimInput& in) const;
    double rateDiscountForPeril(const ApacTransitClaimInput& in) const;
    double rateSurchargeForPeril(const ApacTransitClaimInput& in) const;
    double rateCommissionByAge(const ApacTransitClaimInput& in) const;
    double rateCommissionForTerm(const ApacTransitClaimInput& in) const;
    double rateDiscountByClass(const ApacTransitClaimInput& in) const;
    double rateLevyByRoute(const ApacTransitClaimInput& in) const;
    double rateCommissionByClass(const ApacTransitClaimInput& in) const;
    double rateLoadingForTerm(const ApacTransitClaimInput& in) const;
    std::vector<std::string> validate(const ApacTransitClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
