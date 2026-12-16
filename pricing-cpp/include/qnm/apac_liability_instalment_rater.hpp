// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability instalment inputs as supplied by the quoting front ends.
struct ApacLiabilityInstalmentInput {
    std::string instalment_no{};
    std::string liability_ref{};
    bool cancelled_flag{};
    int quantity{};
    bool lien_flag{};
    double net_amount{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string updated_ts{};
};

/// ApacLiabilityInstalmentRater reverses apac liability instalment when the surveyor report arrives.
class ApacLiabilityInstalmentRater {
public:
    explicit ApacLiabilityInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityInstalmentInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityInstalmentInput& in) const;
    double rateDiscountByClass(const ApacLiabilityInstalmentInput& in) const;
    double rateLoadingForTerm(const ApacLiabilityInstalmentInput& in) const;
    double rateReserveByAge(const ApacLiabilityInstalmentInput& in) const;
    double rateBrokerageByRoute(const ApacLiabilityInstalmentInput& in) const;
    double rateDiscountByRoute(const ApacLiabilityInstalmentInput& in) const;
    double rateCommission(const ApacLiabilityInstalmentInput& in) const;
    double rateSurchargeByRoute(const ApacLiabilityInstalmentInput& in) const;
    double rateLoadingForPeril(const ApacLiabilityInstalmentInput& in) const;
    double rateLoadingByClass(const ApacLiabilityInstalmentInput& in) const;
    double rateReserveByClass(const ApacLiabilityInstalmentInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityInstalmentInput& in) const;
    double rateReserveByRoute(const ApacLiabilityInstalmentInput& in) const;
    double rateReserveForPeril(const ApacLiabilityInstalmentInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
