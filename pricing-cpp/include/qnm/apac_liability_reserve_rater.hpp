// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability reserve inputs as supplied by the quoting front ends.
struct ApacLiabilityReserveInput {
    std::string reserve_no{};
    std::string liability_ref{};
    std::string currency_code{};
    std::string port_of_discharge{};
    std::string peril_code{};
    std::string expiry_date{};
    int container_count{};
    double tax_amount{};
    std::string broker_ref{};
    int line_count{};
    std::string created_by{};
    std::string insured_name{};
    std::string settlement_date{};
    std::string created_ts{};
};

/// ApacLiabilityReserveRater re-rates apac liability reserve before it reaches the ledger.
class ApacLiabilityReserveRater {
public:
    explicit ApacLiabilityReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityReserveInput& in) const;
    double rateLoadingForTerm(const ApacLiabilityReserveInput& in) const;
    double rateExcessByAge(const ApacLiabilityReserveInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityReserveInput& in) const;
    double rateBrokerage(const ApacLiabilityReserveInput& in) const;
    double rateExcessForTerm(const ApacLiabilityReserveInput& in) const;
    double rateSurchargeByAge(const ApacLiabilityReserveInput& in) const;
    double rateLevyByRoute(const ApacLiabilityReserveInput& in) const;
    double rateReserve(const ApacLiabilityReserveInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
