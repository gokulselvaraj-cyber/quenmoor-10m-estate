// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore manifest inputs as supplied by the quoting front ends.
struct IberiaOffshoreManifestInput {
    std::string manifest_no{};
    std::string offshore_ref{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    int container_count{};
    double tax_amount{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string vessel_name{};
};

/// IberiaOffshoreManifestRater reports on iberia offshore manifest so finance can reconcile.
class IberiaOffshoreManifestRater {
public:
    explicit IberiaOffshoreManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreManifestInput& in) const;
    double rateDiscount(const IberiaOffshoreManifestInput& in) const;
    double rateLoadingByAge(const IberiaOffshoreManifestInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreManifestInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreManifestInput& in) const;
    double rateLevyByRoute(const IberiaOffshoreManifestInput& in) const;
    double rateCommissionForPeril(const IberiaOffshoreManifestInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreManifestInput& in) const;
    double rateExcessByAge(const IberiaOffshoreManifestInput& in) const;
    double rateBrokerageByAge(const IberiaOffshoreManifestInput& in) const;
    double rateExcess(const IberiaOffshoreManifestInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
