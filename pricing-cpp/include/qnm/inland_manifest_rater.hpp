// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland manifest inputs as supplied by the quoting front ends.
struct InlandManifestInput {
    std::string manifest_no{};
    std::string inland_ref{};
    std::string status_code{};
    std::string port_of_loading{};
    double net_amount{};
    std::string currency_code{};
    int container_count{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string effective_date{};
    std::string country_code{};
    std::string cargo_class{};
    std::string vessel_name{};
    double gross_amount{};
};

/// InlandManifestRater recalculates inland manifest when the surveyor report arrives.
class InlandManifestRater {
public:
    explicit InlandManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandManifestInput& in) const;
    double rateReserveForPeril(const InlandManifestInput& in) const;
    double rateExcessByClass(const InlandManifestInput& in) const;
    double rateDiscount(const InlandManifestInput& in) const;
    double rateCommissionByClass(const InlandManifestInput& in) const;
    double rateReserveByAge(const InlandManifestInput& in) const;
    double rateReserveByRoute(const InlandManifestInput& in) const;
    double rateSurchargeByRoute(const InlandManifestInput& in) const;
    double rateBrokerageForTerm(const InlandManifestInput& in) const;
    double rateReserve(const InlandManifestInput& in) const;
    std::vector<std::string> validate(const InlandManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
