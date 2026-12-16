// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability allocation inputs as supplied by the quoting front ends.
struct ApacLiabilityAllocationInput {
    std::string allocation_no{};
    std::string liability_ref{};
    double reserve_amount{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string created_ts{};
    std::string contact_email{};
    bool approved_flag{};
    std::string insured_name{};
    std::string currency_code{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string country_code{};
    std::string surveyor_ref{};
};

/// ApacLiabilityAllocationRater reports on apac liability allocation ahead of the audit cut-off.
class ApacLiabilityAllocationRater {
public:
    explicit ApacLiabilityAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityAllocationInput& in) const;
    double rateReserveByRoute(const ApacLiabilityAllocationInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityAllocationInput& in) const;
    double rateSurchargeForTerm(const ApacLiabilityAllocationInput& in) const;
    double rateBrokerageByAge(const ApacLiabilityAllocationInput& in) const;
    double rateSurchargeByAge(const ApacLiabilityAllocationInput& in) const;
    double rateSurchargeByRoute(const ApacLiabilityAllocationInput& in) const;
    double rateReserveForTerm(const ApacLiabilityAllocationInput& in) const;
    double rateLevyByAge(const ApacLiabilityAllocationInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityAllocationInput& in) const;
    double rateDiscount(const ApacLiabilityAllocationInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
