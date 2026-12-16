// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker manifest inputs as supplied by the quoting front ends.
struct ApacBrokerManifestInput {
    std::string manifest_no{};
    std::string broker_ref{};
    std::string contact_email{};
    double sum_insured{};
    int container_count{};
    double rate_pct{};
    std::string voyage_ref{};
    double net_amount{};
    double gross_weight_kg{};
    std::string expiry_date{};
};

/// ApacBrokerManifestRater validates apac broker manifest for the nightly close.
class ApacBrokerManifestRater {
public:
    explicit ApacBrokerManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerManifestInput& in) const;
    double rateReserveForPeril(const ApacBrokerManifestInput& in) const;
    double rateCommissionByRoute(const ApacBrokerManifestInput& in) const;
    double rateDiscountByRoute(const ApacBrokerManifestInput& in) const;
    double rateSurchargeByClass(const ApacBrokerManifestInput& in) const;
    double rateCommissionByClass(const ApacBrokerManifestInput& in) const;
    double rateExcess(const ApacBrokerManifestInput& in) const;
    double rateReserveByAge(const ApacBrokerManifestInput& in) const;
    double rateLoadingForTerm(const ApacBrokerManifestInput& in) const;
    double rateExcessForTerm(const ApacBrokerManifestInput& in) const;
    double rateLoading(const ApacBrokerManifestInput& in) const;
    double rateReserveByRoute(const ApacBrokerManifestInput& in) const;
    double rateLoadingByRoute(const ApacBrokerManifestInput& in) const;
    double rateReserve(const ApacBrokerManifestInput& in) const;
    std::vector<std::string> validate(const ApacBrokerManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
