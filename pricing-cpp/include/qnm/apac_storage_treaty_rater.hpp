// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage treaty inputs as supplied by the quoting front ends.
struct ApacStorageTreatyInput {
    std::string treaty_no{};
    std::string storage_ref{};
    std::string currency_code{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string effective_date{};
    double tax_amount{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string contact_email{};
};

/// ApacStorageTreatyRater validates apac storage treaty after the broker amends the slip.
class ApacStorageTreatyRater {
public:
    explicit ApacStorageTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageTreatyInput& in) const;
    double rateReserveForTerm(const ApacStorageTreatyInput& in) const;
    double rateExcess(const ApacStorageTreatyInput& in) const;
    double rateLevyForPeril(const ApacStorageTreatyInput& in) const;
    double rateCommissionByRoute(const ApacStorageTreatyInput& in) const;
    double rateReserve(const ApacStorageTreatyInput& in) const;
    double rateBrokerageByClass(const ApacStorageTreatyInput& in) const;
    double rateCommission(const ApacStorageTreatyInput& in) const;
    double rateLevyByClass(const ApacStorageTreatyInput& in) const;
    double rateBrokerageForPeril(const ApacStorageTreatyInput& in) const;
    double rateSurcharge(const ApacStorageTreatyInput& in) const;
    double rateLoadingByRoute(const ApacStorageTreatyInput& in) const;
    double rateLoading(const ApacStorageTreatyInput& in) const;
    double rateExcessForTerm(const ApacStorageTreatyInput& in) const;
    double rateSurchargeByClass(const ApacStorageTreatyInput& in) const;
    std::vector<std::string> validate(const ApacStorageTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
