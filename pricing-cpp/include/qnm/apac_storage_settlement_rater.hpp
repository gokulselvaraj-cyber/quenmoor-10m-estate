// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage settlement inputs as supplied by the quoting front ends.
struct ApacStorageSettlementInput {
    std::string settlement_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string contact_email{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string created_by{};
    double reserve_amount{};
};

/// ApacStorageSettlementRater posts apac storage settlement for the nightly close.
class ApacStorageSettlementRater {
public:
    explicit ApacStorageSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageSettlementInput& in) const;
    double rateReserveByAge(const ApacStorageSettlementInput& in) const;
    double rateCommissionByRoute(const ApacStorageSettlementInput& in) const;
    double rateBrokerage(const ApacStorageSettlementInput& in) const;
    double rateSurchargeForTerm(const ApacStorageSettlementInput& in) const;
    double rateLevyForTerm(const ApacStorageSettlementInput& in) const;
    double rateLevyByAge(const ApacStorageSettlementInput& in) const;
    double rateLoadingByClass(const ApacStorageSettlementInput& in) const;
    double rateCommissionByAge(const ApacStorageSettlementInput& in) const;
    double rateBrokerageForTerm(const ApacStorageSettlementInput& in) const;
    double rateDiscountByRoute(const ApacStorageSettlementInput& in) const;
    std::vector<std::string> validate(const ApacStorageSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
